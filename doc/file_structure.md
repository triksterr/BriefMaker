# Текущая файловая структура проекта

Изменения вносятся постоянно в процессе работы.
Метка `[RO]` в комментариях означает readonly: правки только с явного разрешения Alex.
Та же метка для папки распространяется на все содержащиеся в ней файлы, подпапки и файлы в них.
Заголовок файла «ТОЛЬКО ДЛЯ ЧТЕНИЯ» или «READONLY» означает то же самое на уровне файла.
Метки выставляет и снимает Alex или LLM по явному запросу с подтверждением Alex.

C:/Users/Alex/Documents/prog/BriefMaker
|   .briefmaker.json					# Настройка briefmaker.  [RO]
|   .gitignore
|   .gitmodules
|   AGENTS.md							# Общие правила проекта для OpenCode.  [RO]
|   BriefMaker.sln
|   CMakeLists.txt
|   CMakeSettings.json
|   prj_path.bat						# Генерация файла с путём в корень проекта. [RO]
|   README.md							# GitHub ReadMe проекта.
|   
+---.github								#
|   +---workflows						# 	*GitHub Automation.
|           release.yaml
|           
+---.opencode							# **harness OpenCode [RO]
|   |   opencode.json
|   |   
|   +---agents
|   |       reviewer.md
|   |       supervisor.md
|   |       task_analyzer.md
|   |       worker.md
|   |       
|   +---commands
|   |       briefs.md
|   |       review.md
|   |       start-task.md
|   |       status.md
|   |       
|   +---skills
|       +---briefmaker-context
|       |       SKILL.md
|       |       
|       +---code-review
|       |       SKILL.md
|       |       
|       +---task-workflow
|               SKILL.md
|               
+---doc
|   |   !fs.bat									# [RO]
|   |   Coding_rules.md							# [RO]
|   |   file_structure.md						# [RO]
|   |   file_structure.txt						# [RO]
|   |   prj_path.txt							# [RO]
|   |   todo.md									# [RO]
|   |   
|   +---code
|           main.cpp.brief.md
|           
+---get_doc_from_code							# [RO]
|       get_doc_from_code.bat
|       get_doc_from_code.js
|       README.md
|       
+---js
|   |   all-briefs.bat
|   |   all-briefs.js
|   |   briefmaker.bat
|   |   briefmaker.js
|   |   package-lock.json
|   |   package.json
|   |   
|   +---tests
|           test.bat
|           test_comments.cpp
|           test_comments.cpp.brief.md
|           test_js-editor.js
|           test_js-editor.js.brief.md
|           test_js.js
|           test_js.js.brief.md
|           
+---libs
|   +---tree-sitter
|   |   |   .editorconfig
|   |   |   .envrc
|   |   |   .gitattributes
|   |   |   .gitignore
|   |   |   .taplo.toml
|   |   |   build.zig
|   |   |   build.zig.zon
|   |   |   Cargo.lock
|   |   |   Cargo.toml
|   |   |   clippy.toml
|   |   |   CMakeLists.txt
|   |   |   CONTRIBUTING.md
|   |   |   flake.lock
|   |   |   flake.nix
|   |   |   FUNDING.json
|   |   |   LICENSE
|   |   |   Makefile
|   |   |   README.md
|   |   |   rustfmt.toml
|   |   |   
|   |   +---.cargo
|   |   |       config.toml
|   |   |       
|   |   +---.github
|   |   |   |   cliff.toml
|   |   |   |   dependabot.yml
|   |   |   |   FUNDING.yml
|   |   |   |   pull_request_template.md
|   |   |   |   
|   |   |   +---actions
|   |   |   |   +---cache
|   |   |   |           action.yml
|   |   |   |           
|   |   |   +---ISSUE_TEMPLATE
|   |   |   |       bug_report.yml
|   |   |   |       config.yml
|   |   |   |       feature_request.yml
|   |   |   |       
|   |   |   +---scripts
|   |   |   |       close_spam.js
|   |   |   |       close_unresponsive.js
|   |   |   |       remove_response_label.js
|   |   |   |       wasm_stdlib.js
|   |   |   |       
|   |   |   +---workflows
|   |   |           backport.yml
|   |   |           bindgen.yml
|   |   |           build.yml
|   |   |           ci.yml
|   |   |           crate_versions.yml
|   |   |           docs.yml
|   |   |           nvim_ts.yml
|   |   |           release.yml
|   |   |           response.yml
|   |   |           reviewers_remove.yml
|   |   |           sanitize.yml
|   |   |           spam.yml
|   |   |           wasm_exports.yml
|   |   |           
|   |   +---crates
|   |   |   +---cli
|   |   |   |   |   build.rs
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   package.nix
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---benches
|   |   |   |   |       benchmark.rs
|   |   |   |   |       
|   |   |   |   +---eslint
|   |   |   |   |       .gitignore
|   |   |   |   |       index.js
|   |   |   |   |       package-lock.json
|   |   |   |   |       package.json
|   |   |   |   |       
|   |   |   |   +---npm
|   |   |   |   |       .gitignore
|   |   |   |   |       cli.js
|   |   |   |   |       dsl.d.ts
|   |   |   |   |       install.js
|   |   |   |   |       package-lock.json
|   |   |   |   |       package.json
|   |   |   |   |       
|   |   |   |   +---src
|   |   |   |       |   fuzz.rs
|   |   |   |       |   highlight.rs
|   |   |   |       |   init.rs
|   |   |   |       |   input.rs
|   |   |   |       |   logger.rs
|   |   |   |       |   main.rs
|   |   |   |       |   paint.rs
|   |   |   |       |   parse.rs
|   |   |   |       |   playground.html
|   |   |   |       |   playground.rs
|   |   |   |       |   query.rs
|   |   |   |       |   query_testing.rs
|   |   |   |       |   tags.rs
|   |   |   |       |   test.rs
|   |   |   |       |   tests.rs
|   |   |   |       |   test_highlight.rs
|   |   |   |       |   test_tags.rs
|   |   |   |       |   tree_sitter_cli.rs
|   |   |   |       |   util.rs
|   |   |   |       |   version.rs
|   |   |   |       |   wasm.rs
|   |   |   |       |   
|   |   |   |       +---fuzz
|   |   |   |       |       allocations.rs
|   |   |   |       |       corpus_test.rs
|   |   |   |       |       edits.rs
|   |   |   |       |       random.rs
|   |   |   |       |       scope_sequence.rs
|   |   |   |       |       
|   |   |   |       +---templates
|   |   |   |       |       .editorconfig
|   |   |   |       |       binding.go
|   |   |   |       |       binding.gyp
|   |   |   |       |       binding.java
|   |   |   |       |       binding_test.go
|   |   |   |       |       binding_test.js
|   |   |   |       |       build.rs
|   |   |   |       |       build.zig
|   |   |   |       |       build.zig.zon
|   |   |   |       |       cmakelists.cmake
|   |   |   |       |       gitattributes
|   |   |   |       |       gitignore
|   |   |   |       |       go.mod
|   |   |   |       |       grammar.js
|   |   |   |       |       index.d.ts
|   |   |   |       |       index.js
|   |   |   |       |       js-binding.cc
|   |   |   |       |       lib.rs
|   |   |   |       |       makefile
|   |   |   |       |       package.json
|   |   |   |       |       package.swift
|   |   |   |       |       PARSER_NAME.h
|   |   |   |       |       PARSER_NAME.pc.in
|   |   |   |       |       pom.xml
|   |   |   |       |       py-binding.c
|   |   |   |       |       pyproject.toml
|   |   |   |       |       root.zig
|   |   |   |       |       setup.py
|   |   |   |       |       test.java
|   |   |   |       |       test.zig
|   |   |   |       |       tests.swift
|   |   |   |       |       test_binding.py
|   |   |   |       |       _cargo.toml
|   |   |   |       |       __init__.py
|   |   |   |       |       __init__.pyi
|   |   |   |       |       
|   |   |   |       +---tests
|   |   |   |           |   async_boundary_test.rs
|   |   |   |           |   corpus_test.rs
|   |   |   |           |   detect_language.rs
|   |   |   |           |   helpers.rs
|   |   |   |           |   highlight_test.rs
|   |   |   |           |   language_test.rs
|   |   |   |           |   node_test.rs
|   |   |   |           |   parser_test.rs
|   |   |   |           |   pathological_test.rs
|   |   |   |           |   query_test.rs
|   |   |   |           |   tags_test.rs
|   |   |   |           |   test_highlight_test.rs
|   |   |   |           |   test_tags_test.rs
|   |   |   |           |   text_provider_test.rs
|   |   |   |           |   tree_test.rs
|   |   |   |           |   wasm_language_test.rs
|   |   |   |           |   
|   |   |   |           +---helpers
|   |   |   |           |       dirs.rs
|   |   |   |           |       edits.rs
|   |   |   |           |       fixtures.rs
|   |   |   |           |       query_helpers.rs
|   |   |   |           |       
|   |   |   |           +---proc_macro
|   |   |   |               |   Cargo.toml
|   |   |   |               |   
|   |   |   |               +---src
|   |   |   |                       lib.rs
|   |   |   |                       
|   |   |   +---config
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---src
|   |   |   |           tree_sitter_config.rs
|   |   |   |           
|   |   |   +---generate
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---src
|   |   |   |       |   bitvec.rs
|   |   |   |       |   build_tables.rs
|   |   |   |       |   dedup.rs
|   |   |   |       |   dsl.js
|   |   |   |       |   generate.rs
|   |   |   |       |   grammars.rs
|   |   |   |       |   nfa.rs
|   |   |   |       |   node_types.rs
|   |   |   |       |   parser.h.inc
|   |   |   |       |   parse_grammar.rs
|   |   |   |       |   prepare_grammar.rs
|   |   |   |       |   quickjs.rs
|   |   |   |       |   render.rs
|   |   |   |       |   rules.rs
|   |   |   |       |   strpool.rs
|   |   |   |       |   tables.rs
|   |   |   |       |   
|   |   |   |       +---build_tables
|   |   |   |       |       build_lex_table.rs
|   |   |   |       |       build_parse_table.rs
|   |   |   |       |       coincident_tokens.rs
|   |   |   |       |       item.rs
|   |   |   |       |       item_set_builder.rs
|   |   |   |       |       minimize_parse_table.rs
|   |   |   |       |       token_conflicts.rs
|   |   |   |       |       
|   |   |   |       +---prepare_grammar
|   |   |   |       |       expand_repeats.rs
|   |   |   |       |       expand_tokens.rs
|   |   |   |       |       extract_default_aliases.rs
|   |   |   |       |       extract_tokens.rs
|   |   |   |       |       flatten_grammar.rs
|   |   |   |       |       intern_symbols.rs
|   |   |   |       |       pattern.rs
|   |   |   |       |       process_inlines.rs
|   |   |   |       |       
|   |   |   |       +---templates
|   |   |   |               alloc.h
|   |   |   |               array.h
|   |   |   |               
|   |   |   +---highlight
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---include
|   |   |   |   |   +---tree_sitter
|   |   |   |   |           highlight.h
|   |   |   |   |           
|   |   |   |   +---src
|   |   |   |           c_lib.rs
|   |   |   |           highlight.rs
|   |   |   |           
|   |   |   +---language
|   |   |   |   |   build.rs
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---src
|   |   |   |   |       language.rs
|   |   |   |   |       
|   |   |   |   +---wasm
|   |   |   |       +---include
|   |   |   |       |       assert.h
|   |   |   |       |       ctype.h
|   |   |   |       |       endian.h
|   |   |   |       |       inttypes.h
|   |   |   |       |       stdint.h
|   |   |   |       |       stdio.h
|   |   |   |       |       stdlib.h
|   |   |   |       |       string.h
|   |   |   |       |       wchar.h
|   |   |   |       |       wctype.h
|   |   |   |       |       
|   |   |   |       +---unsupported
|   |   |   |           +---tree-sitter-0.26
|   |   |   |                   README.md
|   |   |   |                   stdio.c
|   |   |   |                   stdlib.c
|   |   |   |                   string.c
|   |   |   |                   
|   |   |   +---loader
|   |   |   |   |   binaryen-version
|   |   |   |   |   build.rs
|   |   |   |   |   Cargo.toml
|   |   |   |   |   emscripten-version
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   wasi-sdk-version
|   |   |   |   |   
|   |   |   |   +---src
|   |   |   |           loader.rs
|   |   |   |           
|   |   |   +---tags
|   |   |   |   |   Cargo.toml
|   |   |   |   |   LICENSE
|   |   |   |   |   README.md
|   |   |   |   |   
|   |   |   |   +---include
|   |   |   |   |   +---tree_sitter
|   |   |   |   |           tags.h
|   |   |   |   |           
|   |   |   |   +---src
|   |   |   |           c_lib.rs
|   |   |   |           tags.rs
|   |   |   |           
|   |   |   +---xtask
|   |   |       |   Cargo.toml
|   |   |       |   
|   |   |       +---src
|   |   |               benchmark.rs
|   |   |               build_wasm.rs
|   |   |               bump.rs
|   |   |               check_regex_error_kinds.rs
|   |   |               check_wasm_exports.rs
|   |   |               clippy.rs
|   |   |               embed_sources.rs
|   |   |               fetch.rs
|   |   |               generate.rs
|   |   |               main.rs
|   |   |               test.rs
|   |   |               test_schema.rs
|   |   |               upgrade_wasmtime.rs
|   |   |               
|   |   +---docs
|   |   |   |   .gitignore
|   |   |   |   book.toml
|   |   |   |   package.nix
|   |   |   |   
|   |   |   +---src
|   |   |   |   |   3-syntax-highlighting.md
|   |   |   |   |   4-code-navigation.md
|   |   |   |   |   5-implementation.md
|   |   |   |   |   6-contributing.md
|   |   |   |   |   7-playground.md
|   |   |   |   |   index.md
|   |   |   |   |   SUMMARY.md
|   |   |   |   |   
|   |   |   |   +---assets
|   |   |   |   |   +---css
|   |   |   |   |   |       playground.css
|   |   |   |   |   |       
|   |   |   |   |   +---images
|   |   |   |   |   |       favicon-16x16.png
|   |   |   |   |   |       favicon-32x32.png
|   |   |   |   |   |       tree-sitter-small.png
|   |   |   |   |   |       
|   |   |   |   |   +---js
|   |   |   |   |   |       playground.js
|   |   |   |   |   |       
|   |   |   |   |   +---schemas
|   |   |   |   |           config.schema.json
|   |   |   |   |           grammar.schema.json
|   |   |   |   |           node-types.schema.json
|   |   |   |   |           test-summary.schema.json
|   |   |   |   |           
|   |   |   |   +---cli
|   |   |   |   |       build.md
|   |   |   |   |       complete.md
|   |   |   |   |       dump-languages.md
|   |   |   |   |       fuzz.md
|   |   |   |   |       generate.md
|   |   |   |   |       highlight.md
|   |   |   |   |       index.md
|   |   |   |   |       init-config.md
|   |   |   |   |       init.md
|   |   |   |   |       parse.md
|   |   |   |   |       playground.md
|   |   |   |   |       query.md
|   |   |   |   |       tags.md
|   |   |   |   |       test.md
|   |   |   |   |       version.md
|   |   |   |   |       
|   |   |   |   +---creating-parsers
|   |   |   |   |       1-getting-started.md
|   |   |   |   |       2-the-grammar-dsl.md
|   |   |   |   |       3-writing-the-grammar.md
|   |   |   |   |       4-external-scanners.md
|   |   |   |   |       5-writing-tests.md
|   |   |   |   |       6-publishing.md
|   |   |   |   |       index.md
|   |   |   |   |       
|   |   |   |   +---using-parsers
|   |   |   |       |   1-getting-started.md
|   |   |   |       |   2-basic-parsing.md
|   |   |   |       |   3-advanced-parsing.md
|   |   |   |       |   4-walking-trees.md
|   |   |   |       |   6-static-node-types.md
|   |   |   |       |   7-abi-versions.md
|   |   |   |       |   index.md
|   |   |   |       |   
|   |   |   |       +---queries
|   |   |   |               1-syntax.md
|   |   |   |               2-operators.md
|   |   |   |               3-predicates-and-directives.md
|   |   |   |               4-api.md
|   |   |   |               index.md
|   |   |   |               
|   |   |   +---theme
|   |   |           favicon.png
|   |   |           
|   |   +---lib
|   |   |   |   .ccls
|   |   |   |   Cargo.toml
|   |   |   |   LICENSE
|   |   |   |   package.nix
|   |   |   |   README.md
|   |   |   |   tree-sitter.pc.in
|   |   |   |   
|   |   |   +---binding_rust
|   |   |   |   |   bindings.rs
|   |   |   |   |   build.rs
|   |   |   |   |   ffi.rs
|   |   |   |   |   js_loader.js
|   |   |   |   |   js_loader.rs
|   |   |   |   |   lib.rs
|   |   |   |   |   README.md
|   |   |   |   |   util.rs
|   |   |   |   |   wasm_language.rs
|   |   |   |   |   wasm_stdlib.rs
|   |   |   |   |   
|   |   |   |   +---js_loader
|   |   |   |   |       tests.rs
|   |   |   |   |       
|   |   |   |   +---wasm_stdlib
|   |   |   |           memory_import.rs
|   |   |   |           memory_import_tests.rs
|   |   |   |           
|   |   |   +---binding_web
|   |   |   |   |   .gitattributes
|   |   |   |   |   .gitignore
|   |   |   |   |   CONTRIBUTING.md
|   |   |   |   |   eslint.config.mjs
|   |   |   |   |   package-lock.json
|   |   |   |   |   package.json
|   |   |   |   |   package.nix
|   |   |   |   |   README.md
|   |   |   |   |   tsconfig.json
|   |   |   |   |   vitest.config.ts
|   |   |   |   |   wasm-test-grammars.nix
|   |   |   |   |   
|   |   |   |   +---lib
|   |   |   |   |       exports.txt
|   |   |   |   |       imports.js
|   |   |   |   |       prefix.js
|   |   |   |   |       tree-sitter.c
|   |   |   |   |       web-tree-sitter.d.ts
|   |   |   |   |       
|   |   |   |   +---script
|   |   |   |   |       build.js
|   |   |   |   |       check-artifacts-fresh.ts
|   |   |   |   |       generate-dts.js
|   |   |   |   |       
|   |   |   |   +---src
|   |   |   |   |       bindings.ts
|   |   |   |   |       constants.ts
|   |   |   |   |       edit.ts
|   |   |   |   |       finalization_registry.ts
|   |   |   |   |       index.ts
|   |   |   |   |       language.ts
|   |   |   |   |       lookahead_iterator.ts
|   |   |   |   |       marshal.ts
|   |   |   |   |       node.ts
|   |   |   |   |       parser.ts
|   |   |   |   |       query.ts
|   |   |   |   |       tree.ts
|   |   |   |   |       tree_cursor.ts
|   |   |   |   |       
|   |   |   |   +---test
|   |   |   |           edit.test.ts
|   |   |   |           helper.ts
|   |   |   |           language.test.ts
|   |   |   |           memory.test.ts
|   |   |   |           memory.ts
|   |   |   |           memory_cursor.test.ts
|   |   |   |           memory_unsupported.test.ts
|   |   |   |           node.test.ts
|   |   |   |           parser.test.ts
|   |   |   |           query.test.ts
|   |   |   |           tree.test.ts
|   |   |   |           
|   |   |   +---include
|   |   |   |   +---tree_sitter
|   |   |   |           api.h
|   |   |   |           
|   |   |   +---lldb_pretty_printers
|   |   |   |       table_entry.py
|   |   |   |       tree_sitter_types.py
|   |   |   |       ts_array.py
|   |   |   |       ts_tree.py
|   |   |   |       
|   |   |   +---src
|   |   |       |   alloc.c
|   |   |       |   alloc.h
|   |   |       |   array.h
|   |   |       |   atomic.h
|   |   |       |   error_costs.h
|   |   |       |   get_changed_ranges.c
|   |   |       |   get_changed_ranges.h
|   |   |       |   host.h
|   |   |       |   language.c
|   |   |       |   language.h
|   |   |       |   length.h
|   |   |       |   lexer.c
|   |   |       |   lexer.h
|   |   |       |   lib.c
|   |   |       |   node.c
|   |   |       |   parser.c
|   |   |       |   parser.h
|   |   |       |   point.c
|   |   |       |   point.h
|   |   |       |   query.c
|   |   |       |   reduce_action.h
|   |   |       |   reusable_node.h
|   |   |       |   stack.c
|   |   |       |   stack.h
|   |   |       |   subtree.c
|   |   |       |   subtree.h
|   |   |       |   tree.c
|   |   |       |   tree.h
|   |   |       |   tree_cursor.c
|   |   |       |   tree_cursor.h
|   |   |       |   tree_sitter.def
|   |   |       |   tree_sitter_wasm.def
|   |   |       |   ts_assert.h
|   |   |       |   unicode.h
|   |   |       |   wasm_store.c
|   |   |       |   wasm_store.h
|   |   |       |   
|   |   |       +---portable
|   |   |       |       endian.h
|   |   |       |       
|   |   |       +---unicode
|   |   |       |       ICU_SHA
|   |   |       |       LICENSE
|   |   |       |       ptypes.h
|   |   |       |       README.md
|   |   |       |       umachine.h
|   |   |       |       urename.h
|   |   |       |       utf.h
|   |   |       |       utf16.h
|   |   |       |       utf8.h
|   |   |       |       
|   |   |       +---wasm-stdlib
|   |   |           |   external_scanner_allocator.c
|   |   |           |   external_scanner_stdlib.h
|   |   |           |   imports.txt
|   |   |           |   libc.c
|   |   |           |   README.md
|   |   |           |   stdio.c
|   |   |           |   
|   |   |           +---libc
|   |   |               |   LICENSE
|   |   |               |   README.md
|   |   |               |   
|   |   |               +---ctype
|   |   |               |       alpha.h
|   |   |               |       casemap.h
|   |   |               |       isblank.c
|   |   |               |       iswalnum.c
|   |   |               |       iswalpha.c
|   |   |               |       iswblank.c
|   |   |               |       iswdigit.c
|   |   |               |       iswlower.c
|   |   |               |       iswpunct.c
|   |   |               |       iswspace.c
|   |   |               |       iswupper.c
|   |   |               |       iswxdigit.c
|   |   |               |       punct.h
|   |   |               |       towctrans.c
|   |   |               |       
|   |   |               +---string
|   |   |                       memchr.c
|   |   |                       memcmp.c
|   |   |                       memcpy.c
|   |   |                       memmove.c
|   |   |                       memset.c
|   |   |                       stpncpy.c
|   |   |                       strchr.c
|   |   |                       strchrnul.c
|   |   |                       strcmp.c
|   |   |                       strlen.c
|   |   |                       strncat.c
|   |   |                       strncmp.c
|   |   |                       strncpy.c
|   |   |                       wcschr.c
|   |   |                       wcslen.c
|   |   |                       
|   |   +---test
|   |       +---fixtures
|   |           |   fixtures.json
|   |           |   
|   |           +---error_corpus
|   |           |       c_errors.txt
|   |           |       javascript_errors.txt
|   |           |       json_errors.txt
|   |           |       python_errors.txt
|   |           |       readme.md
|   |           |       ruby_errors.txt
|   |           |       
|   |           +---grammars
|   |           |       .gitkeep
|   |           |       
|   |           +---rust_wasm_web
|   |           |   |   .gitignore
|   |           |   |   Cargo.lock
|   |           |   |   Cargo.toml
|   |           |   |   README.md
|   |           |   |   run.mjs
|   |           |   |   worker.mjs
|   |           |   |   
|   |           |   +---src
|   |           |           rust_wasm_web.rs
|   |           |           
|   |           +---template_corpus
|   |           |       readme.md
|   |           |       ruby_templates.txt
|   |           |       
|   |           +---test_grammars
|   |               |   readme.md
|   |               |   
|   |               +---aliased_inlined_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---aliased_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---aliased_token_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---aliased_unit_reductions
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---aliases_in_root
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---anonymous_error
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---anonymous_tokens_with_escaped_chars
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---associativity_left
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---associativity_left_with_lower_precedence_shift
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---associativity_missing
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---associativity_right
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---associativity_right_with_lower_precedence_shift
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---basic_cst
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---conflicting_precedence
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---conflict_in_repeat_rule
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---conflict_in_repeat_rule_after_external_token
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---depends_on_column
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---depends_on_column_failed_scan
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---depends_on_column_repetition
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---duplicate_reduction_precedence
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---dynamic_precedence
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---eof_basic
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_dropped_branch
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_duplicate_reduction
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_misplaced
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_repeat_terminated
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_repeat_via_nullable_rule
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---eof_repeat_via_rule
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---epsilon_external_extra_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---epsilon_external_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---epsilon_rules
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---error_recovery_loop
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---external_and_internal_anonymous_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       scanner.c
|   |               |       
|   |               +---external_and_internal_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---external_extra_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---external_lookahead_eof_boundary
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---external_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---external_unicode_column_alignment
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       README.md
|   |               |       scanner.c
|   |               |       
|   |               +---external_word_token
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---extra_non_terminals
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---extra_non_terminals_with_shared_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---field_lookup_through_hidden_nodes
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---field_on_hidden_rule
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---get_col_eof
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---get_col_should_hang_not_crash
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---immediate_tokens
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---indirect_recursion_in_transitions
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---inlined_aliased_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---inline_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---inverted_external_token
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       scanner.c
|   |               |       
|   |               +---invisible_start_rule
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---last_child_anchor_past_hidden_repeat
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---lexical_conflicts_due_to_state_merging
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---named_precedences
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.txt
|   |               |       
|   |               +---named_rule_aliased_as_anonymous
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---nested_inlined_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---next_sibling_from_zwt
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---partially_resolved_conflict
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       readme.txt
|   |               |       
|   |               +---precedence_on_single_child_missing
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---precedence_on_single_child_negative
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---precedence_on_single_child_positive
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---precedence_on_subsequence
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---precedence_on_token
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---readme_grammar
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---reserved_words
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---reserved_word_merging
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---reuse_before_extra_non_terminal
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---reuse_missing_first_leaf
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---start_rule_is_blank
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---start_rule_is_token
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---terminal_supertype
|   |               |       expected_error.txt
|   |               |       grammar.js
|   |               |       
|   |               +---unicode_classes
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       
|   |               +---unused_rules
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       readme.md
|   |               |       
|   |               +---uses_current_column
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---utf16_surrogate_oob
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---wasm_realloc_clobber_region
|   |               |       corpus.txt
|   |               |       grammar.js
|   |               |       scanner.c
|   |               |       
|   |               +---wasm_realloc_overflow_heap
|   |                       corpus.txt
|   |                       grammar.js
|   |                       scanner.c
|   |                       
|   +---tree-sitter-cpp
|   |   |   .editorconfig
|   |   |   .gitattributes
|   |   |   .gitignore
|   |   |   binding.gyp
|   |   |   Cargo.lock
|   |   |   Cargo.toml
|   |   |   CMakeLists.txt
|   |   |   eslint.config.mjs
|   |   |   go.mod
|   |   |   go.sum
|   |   |   grammar.js
|   |   |   LICENSE
|   |   |   Makefile
|   |   |   package-lock.json
|   |   |   package.json
|   |   |   Package.resolved
|   |   |   Package.swift
|   |   |   pyproject.toml
|   |   |   README.md
|   |   |   setup.py
|   |   |   tree-sitter.json
|   |   |   
|   |   +---.github
|   |   |   |   dependabot.yml
|   |   |   |   FUNDING.yml
|   |   |   |   
|   |   |   +---ISSUE_TEMPLATE
|   |   |   |       bug_report.yml
|   |   |   |       config.yml
|   |   |   |       feature_request.yml
|   |   |   |       
|   |   |   +---workflows
|   |   |           ci.yml
|   |   |           fuzz.yml
|   |   |           lint.yml
|   |   |           publish.yml
|   |   |           
|   |   +---bindings
|   |   |   +---c
|   |   |   |       tree-sitter-cpp.h
|   |   |   |       tree-sitter-cpp.pc.in
|   |   |   |       
|   |   |   +---go
|   |   |   |       binding.go
|   |   |   |       binding_test.go
|   |   |   |       
|   |   |   +---node
|   |   |   |       binding.cc
|   |   |   |       binding_test.js
|   |   |   |       index.d.ts
|   |   |   |       index.js
|   |   |   |       
|   |   |   +---python
|   |   |   |   +---tests
|   |   |   |   |       test_binding.py
|   |   |   |   |       
|   |   |   |   +---tree_sitter_cpp
|   |   |   |           binding.c
|   |   |   |           py.typed
|   |   |   |           __init__.py
|   |   |   |           __init__.pyi
|   |   |   |           
|   |   |   +---rust
|   |   |   |       build.rs
|   |   |   |       lib.rs
|   |   |   |       
|   |   |   +---swift
|   |   |       +---TreeSitterCPP
|   |   |       |       cpp.h
|   |   |       |       
|   |   |       +---TreeSitterCPPTests
|   |   |               TreeSitterCPPTests.swift
|   |   |               
|   |   +---examples
|   |   |       marker-index.h
|   |   |       rule.cc
|   |   |       
|   |   +---queries
|   |   |       highlights.scm
|   |   |       injections.scm
|   |   |       tags.scm
|   |   |       
|   |   +---src
|   |   |   |   grammar.json
|   |   |   |   node-types.json
|   |   |   |   parser.c
|   |   |   |   scanner.c
|   |   |   |   
|   |   |   +---tree_sitter
|   |   |           alloc.h
|   |   |           array.h
|   |   |           parser.h
|   |   |           
|   |   +---test
|   |       +---corpus
|   |       |   |   ambiguities.txt
|   |       |   |   concepts.txt
|   |       |   |   declarations.txt
|   |       |   |   definitions.txt
|   |       |   |   expressions.txt
|   |       |   |   microsoft.txt
|   |       |   |   modules.txt
|   |       |   |   reflection.txt
|   |       |   |   statements.txt
|   |       |   |   types.txt
|   |       |   |   
|   |       |   +---c
|   |       |           ambiguities.txt
|   |       |           crlf.txt
|   |       |           declarations.txt
|   |       |           expressions.txt
|   |       |           microsoft.txt
|   |       |           preprocessor.txt
|   |       |           statements.txt
|   |       |           types.txt
|   |       |           
|   |       +---highlight
|   |               keywords.cpp
|   |               names.cpp
|   |               
|   +---tree-sitter-javascript
|       |   .editorconfig
|       |   .gitattributes
|       |   .gitignore
|       |   binding.gyp
|       |   Cargo.lock
|       |   Cargo.toml
|       |   CMakeLists.txt
|       |   eslint.config.mjs
|       |   go.mod
|       |   go.sum
|       |   grammar.js
|       |   LICENSE
|       |   Makefile
|       |   package-lock.json
|       |   package.json
|       |   Package.resolved
|       |   Package.swift
|       |   pyproject.toml
|       |   README.md
|       |   setup.py
|       |   tree-sitter.json
|       |   
|       +---.github
|       |   |   dependabot.yml
|       |   |   FUNDING.yml
|       |   |   
|       |   +---ISSUE_TEMPLATE
|       |   |       bug_report.md
|       |   |       feature_request.md
|       |   |       
|       |   +---workflows
|       |           ci.yml
|       |           fuzz.yml
|       |           lint.yml
|       |           publish.yml
|       |           
|       +---bindings
|       |   +---c
|       |   |   |   tree-sitter-javascript.pc.in
|       |   |   |   
|       |   |   +---tree_sitter
|       |   |           tree-sitter-javascript.h
|       |   |           
|       |   +---go
|       |   |       binding.go
|       |   |       binding_test.go
|       |   |       
|       |   +---node
|       |   |       binding.cc
|       |   |       binding_test.js
|       |   |       index.d.ts
|       |   |       index.js
|       |   |       
|       |   +---python
|       |   |   +---tests
|       |   |   |       test_binding.py
|       |   |   |       
|       |   |   +---tree_sitter_javascript
|       |   |           binding.c
|       |   |           py.typed
|       |   |           __init__.py
|       |   |           __init__.pyi
|       |   |           
|       |   +---rust
|       |   |       build.rs
|       |   |       lib.rs
|       |   |       
|       |   +---swift
|       |       +---TreeSitterJavaScript
|       |       |       javascript.h
|       |       |       
|       |       +---TreeSitterJavaScriptTests
|       |               TreeSitterJavaScriptTests.swift
|       |               
|       +---examples
|       |       jquery.js
|       |       text-editor-component.js
|       |       
|       +---queries
|       |       highlights-jsx.scm
|       |       highlights-params.scm
|       |       highlights.scm
|       |       injections.scm
|       |       locals.scm
|       |       tags.scm
|       |       
|       +---src
|       |   |   grammar.json
|       |   |   node-types.json
|       |   |   parser.c
|       |   |   scanner.c
|       |   |   
|       |   +---tree_sitter
|       |           alloc.h
|       |           array.h
|       |           parser.h
|       |           
|       +---test
|           +---corpus
|           |       destructuring.txt
|           |       expressions.txt
|           |       injectables.txt
|           |       literals.txt
|           |       semicolon_insertion.txt
|           |       statements.txt
|           |       
|           +---highlight
|           |       functions.js
|           |       imports.js
|           |       injection.js
|           |       keywords.js
|           |       variables.js
|           |       
|           +---tags
|                   classes.js
|                   functions.js
|                   
+---scripts										# [RO]
|       build.bat
|       configure.bat
|       pvs_check.bat
|       run_tests.ps1
|       test.bat
|       
+---src
|       all-briefs.bat
|       all-briefs.ps1
|       all-briefs_.ps1
|       BriefMaker.bat
|       main.cpp
|       
+---tasks
|   |   !TODO.md
|   |   README.md								# [RO]
|   |   _log-template.md						# [RO]
|   |   _task-template.md						# [RO]
|   |   _todo-template.md						# [RO]
|   |   
|   +---old
|           .gitkeep
|           T-001-harness-setup-log.md
|           T-001-harness-setup.md
|           T-002-pvs-fixes-log.md
|           T-002-pvs-fixes.md
|           T-003-fix-cpp-comments-log.md
|           T-003-fix-cpp-comments.md
|           T-004-js-parity-log.md
|           T-004-js-parity.md
|           T-009-ctor-initializers-log.md
|           T-009-ctor-initializers.md
|           
+---tests
|   |   !tests.md
|   |   c++_tests.bat
|   |   test_comments.cpp
|   |   test_comments.cpp.brief.md
|   |   test_js-editor.js
|   |   test_js-editor.js.brief.md
|   |   test_js.js
|   |   test_js.js.brief.md
|   |   
|   +---cases
|   |   |   callback_scope.cpp
|   |   |   callback_scope.h
|   |   |   comments.cpp
|   |   |   comments.h
|   |   |   ctor_initializers.cpp
|   |   |   ctor_initializers.h
|   |   |   edge_cases.h
|   |   |   js_comments.js
|   |   |   js_structures.js
|   |   |   structures.cpp
|   |   |   structures.h
|   |   |   
|   |   +---mylogger
|   |           BlockBuffer.h
|   |           ClipboardMonitor.cpp
|   |           EventQueue.h
|   |           KeyboardHook.h
|   |           KeyConverter.h
|   |           LogFile.cpp
|   |           LogFile.h
|   |           LogPath.h
|   |           WriterCore.h
|   |           
|   +---expected
|   |   +---en
|   |   |   |   callback_scope.cpp.brief.md
|   |   |   |   callback_scope.h.brief.md
|   |   |   |   comments.cpp.brief.md
|   |   |   |   comments.h.brief.md
|   |   |   |   ctor_initializers.cpp.brief.md
|   |   |   |   ctor_initializers.h.brief.md
|   |   |   |   edge_cases.h.brief.md
|   |   |   |   js_comments.js.brief.md
|   |   |   |   js_structures.js.brief.md
|   |   |   |   structures.cpp.brief.md
|   |   |   |   structures.h.brief.md
|   |   |   |   
|   |   |   +---mylogger
|   |   |           BlockBuffer.h.brief.md
|   |   |           ClipboardMonitor.cpp.brief.md
|   |   |           EventQueue.h.brief.md
|   |   |           KeyboardHook.h.brief.md
|   |   |           KeyConverter.h.brief.md
|   |   |           LogFile.cpp.brief.md
|   |   |           LogFile.h.brief.md
|   |   |           LogPath.h.brief.md
|   |   |           WriterCore.h.brief.md
|   |   |           
|   |   +---ru
|   |       |   callback_scope.cpp.brief.md
|   |       |   callback_scope.h.brief.md
|   |       |   comments.cpp.brief.md
|   |       |   comments.h.brief.md
|   |       |   ctor_initializers.cpp.brief.md
|   |       |   ctor_initializers.h.brief.md
|   |       |   edge_cases.h.brief.md
|   |       |   js_comments.js.brief.md
|   |       |   js_structures.js.brief.md
|   |       |   structures.cpp.brief.md
|   |       |   structures.h.brief.md
|   |       |   
|   |       +---mylogger
|   |               BlockBuffer.h.brief.md
|   |               ClipboardMonitor.cpp.brief.md
|   |               EventQueue.h.brief.md
|   |               KeyboardHook.h.brief.md
|   |               KeyConverter.h.brief.md
|   |               LogFile.cpp.brief.md
|   |               LogFile.h.brief.md
|   |               LogPath.h.brief.md
|   |               WriterCore.h.brief.md
|   |               
|   +---test_prj
|       |   run-tests.ps1
|       |   
|       +---doc
|       |   +---code
|       +---old
|       |       legacy.cpp
|       |       
|       +---src
|       |   |   main.cpp
|       |   |   
|       |   +---core
|       |   |       engine.cpp
|       |   |       
|       |   +---utils
|       |           factory.js
|       |           helpers.js
|       |           
|       +---utils
|           +---briefmaker
|               |   all-briefs.bat
|               |   all-briefs.ps1
|               |   BriefMaker.exe
|               |   
|               +---js
|                       all-briefs.bat
|                       all-briefs.js
|                       briefmaker.bat
|                       briefmaker.js
|                       package-lock.json
|                       package.json
|                       
+---utils											# [RO]
|   |   !briefs.bat
|   |   .briefmaker_ex.json
|   |   all-briefs.bat
|   |   all-briefs.ps1
|   |   BriefMaker.bat
|   |   BriefMaker.exe
|   |   del-briefs.bat
|   |   new-config.bat
|   |   
|   +---common
|   |       gen_file_structure.cmd
|   |       gen_file_structure.md
|   |       gen_file_structure.py
|   |       make_file_structure.bat
|   |       
|   +---mass
|   |       mass-op.ps1
|   |       mass.bat
|   |       README.md
|   |       
|   +---txtEdit
|       |   addfile.bat
|       |   addline.bat
|       |   addtxt.bat
|       |   cf.bat
|       |   delline.bat
|       |   find-line.bat
|       |   find-ln.bat
|       |   find-pos.bat
|       |   getline.bat
|       |   insline.bat
|       |   inslines.bat
|       |   instxt.bat
|       |   README.md
|       |   replace-m.bat
|       |   replace.bat
|       |   
|       +---awk
|       |   |   awk.exe
|       |   |   msys-2.0.dll
|       |   |   msys-gcc_s-seh-1.dll
|       |   |   msys-gmp-10.dll
|       |   |   msys-iconv-2.dll
|       |   |   msys-intl-8.dll
|       |   |   msys-mpfr-6.dll
|       |   |   msys-ncursesw6.dll
|       |   |   msys-readline8.dll
|       |   |   
|       |   +---etc
|       |   |       nsswitch.conf
|       |   |       
|       |   +---lib
|       |   |       grcat.exe
|       |   |       pwcat.exe
|       |   |       
|       |   +---usr
|       |       +---share
|       |           +---awk
|       |                   assert.awk
|       |                   bits2str.awk
|       |                   cliff_rand.awk
|       |                   ctime.awk
|       |                   ftrans.awk
|       |                   getopt.awk
|       |                   gettime.awk
|       |                   group.awk
|       |                   have_mpfr.awk
|       |                   inplace.awk
|       |                   intdiv0.awk
|       |                   isnumeric.awk
|       |                   join.awk
|       |                   libintl.awk
|       |                   noassign.awk
|       |                   ns_passwd.awk
|       |                   ord.awk
|       |                   passwd.awk
|       |                   processarray.awk
|       |                   quicksort.awk
|       |                   readable.awk
|       |                   readfile.awk
|       |                   rewind.awk
|       |                   round.awk
|       |                   shellquote.awk
|       |                   strtonum.awk
|       |                   tocsv.awk
|       |                   walkarray.awk
|       |                   zerofile.awk
|       |                   
|       +---scrs
|               addfile.awk
|               addline.awk
|               addtxt.awk
|               awk-f.bat
|               awk.bat
|               delline.awk
|               find-line.awk
|               find-ln.awk
|               find-pos.awk
|               getline.awk
|               insline.awk
|               inslines.awk
|               instxt.awk
|               replace-m.awk
|               replace.awk
|               
+---vs
        BriefMaker.vcxproj
        tree-sitter-core.vcxproj
        tree-sitter-cpp.vcxproj
        tree-sitter-javascript.vcxproj
        
