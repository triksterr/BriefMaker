#!/usr/bin/env node

// @file briefmaker.js
// Генератор структурных брифов BriefMaker (JS-версия): разбор C++ и JavaScript через Tree-sitter,
// извлечение сущностей и комментариев, формирование Markdown-брифа.

const fs = require('fs');
const path = require('path');
const Parser = require('tree-sitter');
const Cpp = require('tree-sitter-cpp');
const JavaScript = require('tree-sitter-javascript');

// ==========================================
// ЛОКАЛИЗАЦИЯ (i18n)
// ==========================================
const STRINGS_EN = {
    fileLabel: 'File: ',
    classType: 'Class',
    methodType: 'Method',
    functionType: 'Function',
    macroType: 'Macro',
    constantType: 'Constant',
    typeAliasType: 'TypeAlias',
    fieldType: 'Field',
    enumType: 'Enum',
    enumeratorType: 'Enumerator',
    getterType: 'Method (getter)',
    setterType: 'Method (setter)',
    lineSingle: 'Line: ',
    lineRange: 'Lines: ',
    returns: 'Returns: ',
    usage: 'Usage: briefmaker <input_file> [output_path] [-ru]',
    fileNotFound: 'File not found: ',
    unsupportedExt: 'Unsupported extension: ',
    briefCreated: 'Brief successfully created: ',
    error: 'Error: ',
    langEnabled: ''
};

const STRINGS_RU = {
    fileLabel: 'Файл: ',
    classType: 'Класс',
    methodType: 'Метод',
    functionType: 'Функция',
    macroType: 'Макрос',
    constantType: 'Константа',
    typeAliasType: 'Псевдоним типа',
    fieldType: 'Поле',
    enumType: 'Перечисление',
    enumeratorType: 'Элемент',
    getterType: 'Метод (геттер)',
    setterType: 'Метод (сеттер)',
    lineSingle: 'Стр: ',
    lineRange: 'Стр: ',
    returns: 'Возвращает: ',
    usage: 'Использование: briefmaker <входной_файл> [путь_вывода] [-ru]',
    fileNotFound: 'Файл не найден: ',
    unsupportedExt: 'Неподдерживаемое расширение: ',
    briefCreated: 'Бриф успешно создан: ',
    error: 'Ошибка: ',
    langEnabled: 'Включён русский язык интерфейса.'
};

// ==========================================
// УТИЛИТЫ
// ==========================================
/** @brief Читает файл в строку UTF-8 и снимает BOM. */
function readFileToUtf8String(filePath) {
    let content = fs.readFileSync(filePath, 'utf8');
    if (content.charCodeAt(0) === 0xFEFF) {
        content = content.slice(1);
    }
    return content;
}

/** @brief Удаляет пробельные символы по краям строки. */
function trimString(s) {
    return s.trim();
}

/** @brief Схлопывает пробелы и отрезает инлайн-комментарии от сигнатуры. */
function removeInlineCommentsFromSignature(rawSig) {
    let sig = rawSig.replace(/[\r\n]/g, ' ').replace(/\s+/g, ' ');
    let inString = false;
    let stringChar = '';

    for (let i = 0; i < sig.length; i++) {
        const c = sig[i];
        if (!inString) {
            if (c === '"' || c === "'" || c === '`') {
                inString = true;
                stringChar = c;
            } else if (c === '/' && i + 1 < sig.length) {
                if (sig[i + 1] === '/' || sig[i + 1] === '*') {
                    return trimString(sig.slice(0, i));
                }
            }
        } else {
            if (c === stringChar) {
                let backslashes = 0;
                for (let j = i - 1; j >= 0 && sig[j] === '\\'; j--) backslashes++;
                if (backslashes % 2 === 0) inString = false;
            }
        }
    }
    return trimString(sig);
}

/** @brief Очищает строку комментария от Doxygen-тегов и разделителей. */
function cleanDoxygenLine(line, S) {
    const l = trimString(line);
    if (!l) return '';

    // ФИЛЬТР: Игнорируем графические разделители
    if (/^[=\-*#~]+$/.test(l)) return '';

    let m;
    if ((m = l.match(/^@(?:brief|details)\s+(.*)/i))) return m[1];
    if ((m = l.match(/^@param\s+(\w+)\s*(.*)/i))) return `${m[1]}: ${m[2]}`;
    if ((m = l.match(/^@return\s*(.*)/i))) return `${S.returns}${m[1]}`;
    if (l.match(/^@(?:author|date|version|file|class|struct|namespace|def)\b.*/i)) return '';
    if (l.match(/^@[a-zA-Z]+\b.*/)) return '';

    return l;
}

/** @brief Проверяет, является ли объявление функцией. */
function isFunctionDeclaration(node) {
    for (let i = 0; i < node.childCount; i++) {
        const child = node.child(i);
        if (child.type === 'function_declarator') return true;
        if (child.type === 'pointer_declarator' || child.type === 'reference_declarator') {
            for (let j = 0; j < child.childCount; j++) {
                if (child.child(j).type === 'function_declarator') return true;
            }
        }
    }
    return false;
}

/** @brief Проверяет, что перед комментарием в его строке есть только пробелы. */
function isLineStartOnlyWhitespace(code, pos) {
    if (pos > code.length) return false;
    let lineStart = pos;
    while (lineStart > 0 && code[lineStart - 1] !== '\n') {
        lineStart--;
    }
    for (let i = lineStart; i < pos; i++) {
        const ch = code[i];
        if (ch !== ' ' && ch !== '\t' && ch !== '\r') return false;
    }
    return true;
}

/** @brief Проверяет, что между концом сущности и комментарием только разделители. */
function isCommentDirectlyAfterEntity(code, from, to) {
    if (from > to || to > code.length) return false;
    for (let i = from; i < to; i++) {
        const ch = code[i];
        if (ch !== ' ' && ch !== '\t' && ch !== '\r' && ch !== ';' && ch !== ',') {
            return false;
        }
    }
    return true;
}

/** @brief Снимает с одной строки комментария маркеры //, ///, блочных комментариев, * и <. */
function cleanRawCommentLine(rawLine) {
    let l = trimString(rawLine);
    if (!l) return '';
    if (l === '/**/' || l === '/*/' || l === '/*!*/' || l === '/***/') return '';

    let stripAngle = false;
    if (l.startsWith('///<') || l.startsWith('//!<') ||
        l.startsWith('/**<') || l.startsWith('/*!<')) {
        l = l.slice(4);
        stripAngle = true;
    } else if (l.startsWith('///') || l.startsWith('//!') ||
        l.startsWith('/**') || l.startsWith('/*!')) {
        l = l.slice(3);
        stripAngle = true;
    } else if (l.startsWith('//') || l.startsWith('/*')) {
        l = l.slice(2);
    }

    if (l.endsWith('*/')) {
        l = l.slice(0, -2);
    }
    l = trimString(l);
    while (l.startsWith('*')) {
        l = trimString(l.slice(1));
    }
    if (stripAngle && l.startsWith('<')) {
        l = trimString(l.slice(1));
    }
    return l;
}

/** @brief Рекурсивно ищет реальный (не MISSING) разделитель `::`. */
function hasRealQualifiedSeparator(node) {
    if (node.type === '::' && !node.isMissing) return true;
    for (let i = 0; i < node.childCount; i++) {
        if (hasRealQualifiedSeparator(node.child(i))) return true;
    }
    return false;
}

/** @brief Проверяет, что имя функции/метода квалифицировано через `::`. */
function hasQualifiedFunctionName(node) {
    if (node.type === 'function_declarator') {
        for (let i = 0; i < node.childCount; i++) {
            const child = node.child(i);
            if (child.type !== 'qualified_identifier') continue;
            // В JS-биндинге качество разбора может давать qualified_identifier
            // с MISSING-разделителем :: (например, CALLBACK WndProc);
            // настоящий :: может находиться во вложенном qualified_identifier.
            if (hasRealQualifiedSeparator(child)) return true;
        }
        return false;
    }
    if (node.type === 'declaration' ||
        node.type === 'field_declaration' ||
        node.type === 'function_definition' ||
        node.type === 'pointer_declarator' ||
        node.type === 'reference_declarator' ||
        node.type === 'template_declaration') {
        for (let i = 0; i < node.childCount; i++) {
            if (hasQualifiedFunctionName(node.child(i))) return true;
        }
    }
    return false;
}

// ==========================================
// ГЛАВНЫЙ КЛАСС-ПАРСЕР
// ==========================================
/** @brief Генератор брифов: обход AST, классификация сущностей и привязка комментариев. */
class BriefGenerator {
    /** @brief Конструктор с набором локализованных строк. */
    constructor(S) {
        this.S = S;
        this.entities = [];
        this.comments = [];
        this.code = '';
        this.pendingDeclaration = null;
    }

    /** @brief Рекурсивно собирает все узлы комментариев дерева. */
    collectComments(node) {
        if (node.type === 'comment') {
            this.comments.push({
                text: this.code.substring(node.startIndex, node.endIndex),
                startLine: node.startPosition.row + 1,
                endLine: node.endPosition.row + 1,
                startByte: node.startIndex,
                endByte: node.endIndex,
                used: false
            });
        }
        for (let i = 0; i < node.childCount; i++) {
            this.collectComments(node.child(i));
        }
    }

    /** @brief Добавляет сущность для члена объектного литерала JS. */
    processObjectMember(key, valueNode, prefix, parentNode, depth, isGetter = false, isSetter = false)
    {
        const valueType = valueNode.type;

        if (valueType === 'method_definition' ||
            valueType === 'function_expression' ||
            valueType === 'arrow_function' ||
            valueType === 'generator_function')
        {

            let sig = '';
            let body = null;
            for (let k = 0; k < valueNode.childCount; k++)
            {
                const mChild = valueNode.child(k);
                if (mChild.type === 'statement_block')
                {
                    body = mChild;
                    break;
                }
            }

            if (body)
            {
                sig = this.code.substring(valueNode.startIndex, body.startIndex);
            } else
            {
                sig = this.code.substring(valueNode.startIndex, valueNode.endIndex);
            }

            sig = removeInlineCommentsFromSignature(sig);

            // Извлекаем только параметры, отбрасывая async/get/set/имя
            const parenIdx = sig.indexOf('(');
            if (parenIdx !== -1)
            {
                sig = key + sig.substring(parenIdx);
            } else
            {
                sig = key + '()';
            }

            let type = this.S.methodType;
            if (isGetter) type = this.S.getterType;
            else if (isSetter) type = this.S.setterType;

            this.entities.push({
                type: type,
                prefix: prefix,
                signature: sig,
                comment: '',
                startLine: parentNode.startPosition.row + 1,
                endLine: parentNode.endPosition.row + 1,
                startByte: parentNode.startIndex,
                endByte: parentNode.endIndex
            });
        }
        else if (valueType === 'object')
        {
            // 1. СНАЧАЛА создаём запись для родительского поля
            let valueText = this.code.substring(valueNode.startIndex, valueNode.endIndex);
            valueText = removeInlineCommentsFromSignature(valueText);

            this.entities.push({
                type: this.S.fieldType,
                prefix: prefix,
                signature: `${key} = ${valueText}`,
                comment: '',
                startLine: parentNode.startPosition.row + 1,
                endLine: parentNode.endPosition.row + 1,
                startByte: parentNode.startIndex,
                endByte: parentNode.endIndex
            });

            // 2. ПОТОМ рекурсивно обрабатываем содержимое
            const newPrefix = prefix ? `${prefix}${key}` : key;
            this.processObjectLiteral(valueNode, newPrefix, depth + 1);
        }
        else
        {
            // Обычное поле
            let valueText = this.code.substring(valueNode.startIndex, valueNode.endIndex);
            valueText = removeInlineCommentsFromSignature(valueText);

            this.entities.push({
                type: this.S.fieldType,
                prefix: prefix,
                signature: `${key} = ${valueText}`,
                comment: '',
                startLine: parentNode.startPosition.row + 1,
                endLine: parentNode.endPosition.row + 1,
                startByte: parentNode.startIndex,
                endByte: parentNode.endIndex
            });
        }
    }

    /** @brief Рекурсивно разбирает объектный литерал JS (в т.ч. фабрики). */
    processObjectLiteral(objectNode, prefix, depth = 0)
    {
        if (depth > 5) return;

        // Нормализуем префикс: всегда заканчивается точкой (если не пустой)
        const normalizedPrefix = prefix ? (prefix.endsWith('.') ? prefix : prefix + '.') : '';

        for (let i = 0; i < objectNode.childCount; i++)
        {
            const child = objectNode.child(i);
            const childType = child.type;

            // ===== СЛУЧАЙ 1: Обычная пара key: value =====
            if (childType === 'pair')
            {
                let key = '';
                let valueNode = null;
                let foundColon = false;

                for (let j = 0; j < child.childCount; j++)
                {
                    const pairChild = child.child(j);

                    if (pairChild.type === ':')
                    {
                        foundColon = true;
                    } else if (!foundColon)
                    {
                        // Это ключ (до двоеточия)
                        key = this.code.substring(pairChild.startIndex, pairChild.endIndex);
                        // Убираем кавычки, если ключ строковый
                        if (key.startsWith('"') || key.startsWith("'"))
                        {
                            key = key.slice(1, -1);
                        }
                    } else
                    {
                        // Это значение (после двоеточия)
                        valueNode = pairChild;
                    }
                }

                if (key && valueNode)
                {
                    this.processObjectMember(key, valueNode, normalizedPrefix, child, depth);
                }
            }
            // ===== СЛУЧАЙ 2: Shorthand-метод напрямую (async init() {...}, get foo() {...}) =====
            else if (childType === 'method_definition')
            {
                let methodName = '';
                let isGetter = false;
                let isSetter = false;

                for (let j = 0; j < child.childCount; j++)
                {
                    const mChild = child.child(j);
                    const text = this.code.substring(mChild.startIndex, mChild.endIndex);
                    if (text === 'get') isGetter = true;
                    else if (text === 'set') isSetter = true;
                    else if (mChild.type === 'property_identifier' || mChild.type === 'identifier')
                    {
                        if (!methodName) methodName = text;
                    }
                }

                if (methodName)
                {
                    this.processObjectMember(methodName, child, normalizedPrefix, child, depth, isGetter, isSetter);
                }
            }
        }
    }

    /** @brief Добавляет в бриф перечисление и его элементы. */
    processEnum(node, currentPrefix, commentAnchorLine = 0) {
        let name = '';
        let enumeratorList = null;
        for (let i = 0; i < node.childCount; i++) {
            const child = node.child(i);
            if (!name && (child.type === 'type_identifier' || child.type === 'identifier')) {
                name = this.code.substring(child.startIndex, child.endIndex);
            }
            if (child.type === 'enumerator_list') {
                enumeratorList = child;
            }
        }
        if (!name) return;

        const startLine = node.startPosition.row + 1;
        this.entities.push({
            type: this.S.enumType,
            prefix: currentPrefix,
            signature: name,
            comment: '',
            startLine,
            endLine: node.endPosition.row + 1,
            startByte: node.startIndex,
            endByte: node.endIndex,
            commentAnchorLine: commentAnchorLine > 0 ? commentAnchorLine : startLine
        });

        if (!enumeratorList) return;
        const enumPrefix = currentPrefix + name + '::';
        for (let i = 0; i < enumeratorList.childCount; i++) {
            const item = enumeratorList.child(i);
            if (item.type !== 'enumerator') continue;
            let itemName = '';
            for (let j = 0; j < item.childCount; j++) {
                const itemChild = item.child(j);
                if (itemChild.type === 'identifier' || itemChild.type === 'type_identifier') {
                    itemName = this.code.substring(itemChild.startIndex, itemChild.endIndex);
                    break;
                }
            }
            if (!itemName) continue;
            this.entities.push({
                type: this.S.enumeratorType,
                prefix: enumPrefix,
                signature: itemName,
                comment: '',
                startLine: item.startPosition.row + 1,
                endLine: item.endPosition.row + 1,
                startByte: item.startIndex,
                endByte: item.endIndex
            });
        }
    }

    /** @brief Рекурсивно обходит AST и создаёт записи сущностей. */
    processNode(node, currentPrefix, scope = 'namespace', commentAnchorLine = 0) {
        const type = node.type;
        if (this.pendingDeclaration && type !== 'declaration') {
            this.pendingDeclaration = null;
        }
        const startLine = node.startPosition.row + 1;
        const endLine = node.endPosition.row + 1;
        const startByte = node.startIndex;
        const endByte = node.endIndex;
        const entityAnchorLine = commentAnchorLine > 0 ? commentAnchorLine : startLine;

        // ========== C++ ==========
        if (type === 'namespace_definition') {
            let name = '';
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'namespace_identifier') {
                    name = this.code.substring(child.startIndex, child.endIndex);
                    break;
                }
            }
            // Анонимный namespace не добавляет сегмент в префикс.
            const newPrefix = name ? currentPrefix + name + '::' : currentPrefix;
            for (let i = 0; i < node.childCount; i++) {
                this.processNode(node.child(i), newPrefix, 'namespace');
            }
        }
        else if (type === 'class_specifier' || type === 'struct_specifier') {
            let name = '';
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'type_identifier') {
                    name = this.code.substring(child.startIndex, child.endIndex);
                    break;
                }
            }
            this.entities.push({
                type: this.S.classType,
                prefix: currentPrefix,
                signature: name,
                comment: '',
                startLine, endLine, startByte, endByte,
                commentAnchorLine: entityAnchorLine
            });
            const newPrefix = currentPrefix + name + '::';
            for (let i = 0; i < node.childCount; i++) {
                this.processNode(node.child(i), newPrefix, 'class');
            }
        }
        else if (type === 'enum_specifier') {
            this.processEnum(node, currentPrefix, entityAnchorLine);
        }
        else if (type === 'function_definition') {
            let sig = '';
            let body = null;
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                // Обрезаем сигнатуру по телу или списку инициализации конструктора.
                if (child.type === 'compound_statement' || child.type === 'try_statement' ||
                    child.type === 'field_initializer_list') {
                    body = child;
                    break;
                }
            }
            if (body) {
                sig = this.code.substring(startByte, body.startIndex);
            } else {
                sig = this.code.substring(startByte, endByte);
            }
            this.entities.push({
                type: (scope === 'class' || hasQualifiedFunctionName(node)) ? this.S.methodType : this.S.functionType,
                prefix: currentPrefix,
                signature: removeInlineCommentsFromSignature(sig),
                comment: '',
                startLine, endLine, startByte, endByte,
                commentAnchorLine: entityAnchorLine
            });
        }
        else if (type === 'preproc_def' || type === 'preproc_function_def') {
            const text = this.code.substring(startByte, endByte);
            this.entities.push({
                type: this.S.macroType,
                prefix: '',
                signature: removeInlineCommentsFromSignature(text),
                comment: '',
                startLine, endLine, startByte, endByte
            });
        }
        else if (type === 'alias_declaration' || type === 'type_definition') {
            const text = this.code.substring(startByte, endByte);
            this.entities.push({
                type: this.S.typeAliasType,
                prefix: currentPrefix,
                signature: removeInlineCommentsFromSignature(text),
                comment: '',
                startLine, endLine: startLine, startByte, endByte,
                commentAnchorLine: entityAnchorLine
            });
        }
        else if (type === 'declaration' || type === 'field_declaration') {
            let text = this.code.substring(startByte, endByte);
            let entityStartLine = startLine;
            let entityStartByte = startByte;
            let entityAnchor = entityAnchorLine;
            // Особенность JS-биндинга грамматики C++: конструкция вида
            // `static LRESULT CALLBACK hookProc(...);` может разбираться как
            // field_declaration без `;` + следующее declaration; склеиваем их.
            if (type === 'field_declaration' && !text.includes(';') &&
                node.nextSibling && node.nextSibling.type === 'declaration' &&
                isFunctionDeclaration(node.nextSibling)) {
                this.pendingDeclaration = { text, startLine, startByte, anchorLine: entityAnchorLine };
                return;
            }
            if (type === 'declaration' && this.pendingDeclaration) {
                text = this.pendingDeclaration.text + ' ' + text;
                entityStartLine = this.pendingDeclaration.startLine;
                entityStartByte = this.pendingDeclaration.startByte;
                entityAnchor = this.pendingDeclaration.anchorLine;
                this.pendingDeclaration = null;
            }
            if (isFunctionDeclaration(node)) {
                this.entities.push({
                    type: (scope === 'class' || hasQualifiedFunctionName(node)) ? this.S.methodType : this.S.functionType,
                    prefix: currentPrefix,
                    signature: removeInlineCommentsFromSignature(text),
                    comment: '',
                    startLine: entityStartLine, endLine, startByte: entityStartByte, endByte,
                    commentAnchorLine: entityAnchor
                });
            } else {
                this.entities.push({
                    type: scope === 'class' ? this.S.fieldType : this.S.constantType,
                    prefix: currentPrefix,
                    signature: removeInlineCommentsFromSignature(text),
                    comment: '',
                    startLine: entityStartLine, endLine, startByte: entityStartByte, endByte,
                    commentAnchorLine: entityAnchor
                });
            }
        }
        // ========== JS ==========
        else if (type === 'class_declaration') {
            let name = '';
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'identifier' || child.type === 'type_identifier') {
                    name = this.code.substring(child.startIndex, child.endIndex);
                    break;
                }
            }
            this.entities.push({
                type: this.S.classType,
                prefix: currentPrefix,
                signature: name,
                comment: '',
                startLine, endLine, startByte, endByte
            });
            const newPrefix = currentPrefix + name + '.';
            for (let i = 0; i < node.childCount; i++) {
                this.processNode(node.child(i), newPrefix, 'class');
            }
        }
        else if (type === 'method_definition') {
            let sig = '';
            let body = null;
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'statement_block') {
                    body = child;
                    break;
                }
            }
            if (body) {
                sig = this.code.substring(startByte, body.startIndex);
            } else {
                sig = this.code.substring(startByte, endByte);
            }
            this.entities.push({
                type: this.S.methodType,
                prefix: currentPrefix,
                signature: removeInlineCommentsFromSignature(sig),
                comment: '',
                startLine, endLine, startByte, endByte
            });
        }
        else if (type === 'function_declaration') {
            let funcName = '';
            let body = null;
            
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'identifier') {
                    funcName = this.code.substring(child.startIndex, child.endIndex);
                }
                if (child.type === 'statement_block') {
                    body = child;
                }
            }
            
            // Проверяем, возвращает ли функция объект (фабрика)
            let isFactory = false;
            let returnObject = null;
            
            if (body) {
                for (let i = 0; i < body.childCount; i++) {
                    const bodyChild = body.child(i);
                    if (bodyChild.type === 'return_statement') {
                        for (let j = 0; j < bodyChild.childCount; j++) {
                            const returnChild = bodyChild.child(j);
                            if (returnChild.type === 'object') {
                                isFactory = true;
                                returnObject = returnChild;
                                break;
                            }
                        }
                    }
                    if (isFactory) break;
                }
            }
            
            if (isFactory && funcName)
            {
                // 1. СНАЧАЛА добавляем саму функцию-фабрику (чтобы ИИ видел точку входа)
                let sig = '';
                if (body)
                {
                    sig = this.code.substring(startByte, body.startIndex);
                } else
                {
                    sig = this.code.substring(startByte, endByte);
                }
                this.entities.push({
                    type: this.S.functionType,
                    prefix: currentPrefix,
                    signature: removeInlineCommentsFromSignature(sig),
                    comment: '',
                    startLine, endLine, startByte, endByte
                });

                // 2. ПОТОМ разбираем её содержимое - извлекаем члены объекта
                const factoryPrefix = currentPrefix ? `${currentPrefix}.${funcName}` : funcName;
                this.processObjectLiteral(returnObject, factoryPrefix);
            } else {
                // Обычная функция
                let sig = '';
                if (body) {
                    sig = this.code.substring(startByte, body.startIndex);
                } else {
                    sig = this.code.substring(startByte, endByte);
                }
                this.entities.push({
                    type: this.S.functionType,
                    prefix: currentPrefix,
                    signature: removeInlineCommentsFromSignature(sig),
                    comment: '',
                    startLine, endLine, startByte, endByte
                });
            }
        }
        else if (type === 'lexical_declaration' || type === 'variable_declaration') {
            let hasFunction = false;
            for (let i = 0; i < node.childCount; i++) {
                const child = node.child(i);
                if (child.type === 'variable_declarator') {
                    for (let j = 0; j < child.childCount; j++) {
                        const val = child.child(j);
                        if (val.type === 'arrow_function' || 
                            val.type === 'function_expression' ||
                            val.type === 'generator_function') {
                            hasFunction = true;
                            break;
                        }
                    }
                    if (hasFunction) break;
                }
            }

            if (hasFunction) {
                for (let i = 0; i < node.childCount; i++) {
                    const child = node.child(i);
                    if (child.type === 'variable_declarator') {
                        let name = '';
                        let valueNode = null;
                        for (let j = 0; j < child.childCount; j++) {
                            const subChild = child.child(j);
                            if (subChild.type === 'identifier') {
                                name = this.code.substring(subChild.startIndex, subChild.endIndex);
                            } else if (subChild.type === 'arrow_function' || 
                                       subChild.type === 'function_expression' ||
                                       subChild.type === 'generator_function') {
                                valueNode = subChild;
                            }
                        }
                        if (valueNode) {
                            let params = '';
                            for (let k = 0; k < valueNode.childCount; k++) {
                                const vChild = valueNode.child(k);
                                if (vChild.type === 'formal_parameters') {
                                    params = this.code.substring(vChild.startIndex, vChild.endIndex);
                                }
                            }
                            let sig = name + params;
                            if (valueNode.type === 'arrow_function') sig += ' =>';
                            this.entities.push({
                                type: scope === 'class' ? this.S.methodType : this.S.functionType,
                                prefix: currentPrefix,
                                signature: removeInlineCommentsFromSignature(sig),
                                comment: '',
                                startLine: child.startPosition.row + 1,
                                endLine: child.endPosition.row + 1,
                                startByte: child.startIndex,
                                endByte: child.endIndex
                            });
                        }
                    }
                }
            } else {
                const text = this.code.substring(startByte, endByte);
                this.entities.push({
                    type: scope === 'class' ? this.S.fieldType : this.S.constantType,
                    prefix: currentPrefix,
                    signature: removeInlineCommentsFromSignature(text),
                    comment: '',
                    startLine, endLine, startByte, endByte
                });
            }
        }

        // ========== Контейнеры (рекурсия) ==========
        if (['translation_unit', 'linkage_specification', 'declaration_list',
             'field_declaration_list', 'template_declaration', 'program', 'class_body',
             'export_statement', 'export_default_declaration'].includes(type)) {
            const childAnchorLine = type === 'template_declaration' ? startLine : 0;
            for (let i = 0; i < node.childCount; i++) {
                this.processNode(node.child(i), currentPrefix, scope, childAnchorLine);
            }
        }
    }

    /** @brief Привязывает ведущие и хвостовые комментарии к сущностям. */
    attachComments() {
        this.comments.sort((a, b) => a.startByte - b.startByte);

        // Шаг 1: хвостовые комментарии на той же строке после сущности.
        const inlineComments = new Array(this.entities.length).fill('');
        for (let ei = 0; ei < this.entities.length; ei++) {
            const e = this.entities[ei];
            for (const c of this.comments) {
                if (c.used) continue;
                if (c.startLine !== e.endLine) continue;
                if (c.startByte <= e.endByte) continue;
                if (!isCommentDirectlyAfterEntity(this.code, e.endByte, c.startByte)) continue;
                c.used = true;
                inlineComments[ei] = c.text;
                break;
            }
        }

        // Шаг 2: ведущие комментарии — связный блок непосредственно над сущностью.
        for (let ei = 0; ei < this.entities.length; ei++) {
            const e = this.entities[ei];
            const topIndices = [];
            const anchorLine = e.commentAnchorLine > 0 ? e.commentAnchorLine : e.startLine;
            let expectedEndLine = anchorLine - 1;
            for (let ci = this.comments.length - 1; ci >= 0; ci--) {
                const c = this.comments[ci];
                if (c.used || c.endByte >= e.startByte) continue;
                if (!isLineStartOnlyWhitespace(this.code, c.startByte)) continue;
                if (c.endLine === expectedEndLine) {
                    c.used = true;
                    topIndices.push(ci);
                    expectedEndLine = c.startLine - 1;
                } else if (c.endLine < expectedEndLine) {
                    break;
                }
            }
            topIndices.reverse();

            let cleanTop = '';
            for (const ci of topIndices) {
                const lines = this.comments[ci].text.split(/\r?\n/);
                for (const rawLine of lines) {
                    const textLine = cleanRawCommentLine(rawLine);
                    if (!textLine) continue;
                    const cleaned = cleanDoxygenLine(textLine, this.S);
                    if (cleaned) cleanTop += cleaned + '\n';
                }
            }
            if (cleanTop.endsWith('\n')) cleanTop = cleanTop.slice(0, -1);

            let cleanInline = '';
            if (inlineComments[ei]) {
                const lines = inlineComments[ei].split(/\r?\n/);
                for (const rawLine of lines) {
                    const textLine = cleanRawCommentLine(rawLine);
                    if (!textLine) continue;
                    const cleaned = cleanDoxygenLine(textLine, this.S);
                    if (cleaned) cleanInline += cleaned + '\n';
                }
                if (cleanInline.endsWith('\n')) cleanInline = cleanInline.slice(0, -1);
            }

            const outEntity = this.entities[ei];
            outEntity.comment = '';
            if (cleanTop) outEntity.comment += cleanTop;
            if (cleanInline) {
                if (outEntity.comment) outEntity.comment += '\n';
                outEntity.comment += cleanInline;
            }
        }
    }

}

/** @brief Формирует итоговый Markdown-текст брифа. */
function generateMarkdown(filePath, entities, S) {
    let md = `${S.fileLabel}${filePath}\n\n`;
    
    for (const e of entities) {
        const isMethod = (e.type === S.methodType || e.type === S.fieldType ||
                          e.type === S.enumeratorType || e.type === S.getterType ||
                          e.type === S.setterType);
        const hashes = isMethod ? '##' : '#';

        if (e.type === S.macroType) {
            md += `${hashes} ${e.type} ${e.signature}\n`;
        } else {
            md += `${hashes} ${e.type}: ${e.prefix}${e.signature}\n`;
        }
        
        if (e.comment) md += `${e.comment}\n`;
        
        if (e.startLine === e.endLine) {
            md += `${S.lineSingle}${e.startLine}\n\n`;
        } else {
            md += `${S.lineRange}${e.startLine} - ${e.endLine}\n\n`;
        }
    }
    return md;
}

// ==========================================
// MAIN
// ==========================================
/** @brief Точка входа: разбор аргументов, парсинг файла и запись брифа. */
function main() {
    const args = process.argv.slice(2);
    
    let inputPathStr = '';
    let outputPathStr = '';
    let isRussian = false;

    // Разбор аргументов командной строки: входной файл, выходной путь, -ru.
    for (const arg of args) {
        if (arg === '-ru' || arg === '--ru') {
            isRussian = true;
        } else if (!inputPathStr) {
            inputPathStr = arg;
        } else {
            outputPathStr = arg;
        }
    }

    const S = isRussian ? STRINGS_RU : STRINGS_EN;

    if (!inputPathStr) {
        console.error(S.usage);
        process.exit(1);
    }

    if (S.langEnabled) console.log(S.langEnabled);

    // Определяем входной путь и путь результата.
    const inputPath = path.resolve(inputPathStr);
    let outputPath;

    if (outputPathStr) {
        outputPath = outputPathStr;
        if (outputPath.endsWith('/') || outputPath.endsWith('\\')) {
            outputPath = path.join(outputPath, path.basename(inputPath) + '.brief.md');
        }
    } else {
        outputPath = inputPath + '.brief.md';
    }

    if (!fs.existsSync(inputPath)) {
        console.error(`${S.fileNotFound}${inputPath}`);
        process.exit(1);
    }

    // Выбор языка Tree-sitter по расширению файла.
    const ext = path.extname(inputPath).toLowerCase();
    let lang;
    
    if (['.cpp', '.h', '.hpp', '.cc'].includes(ext)) {
        lang = Cpp;
    } else if (['.js', '.jsx', '.ts'].includes(ext)) {
        lang = JavaScript;
    } else {
        console.error(`${S.unsupportedExt}${ext}`);
        process.exit(1);
    }

    try {
        // Чтение файла, разбор AST, сбор сущностей и комментариев, запись брифа.
        const code = readFileToUtf8String(inputPath);

        const parser = new Parser();
        parser.setLanguage(lang);
        const tree = parser.parse(code);
        const rootNode = tree.rootNode;

        const gen = new BriefGenerator(S);
        gen.code = code;
        gen.collectComments(rootNode);
        gen.processNode(rootNode, '');
        gen.attachComments();

        const md = generateMarkdown(path.basename(inputPath), gen.entities, S);
        fs.writeFileSync(outputPath, md, 'utf8');

        console.log(`${S.briefCreated}${outputPath}`);
    } catch (err) {
        console.error(`${S.error}${err.message}`);
        process.exit(1);
    }
}

main();