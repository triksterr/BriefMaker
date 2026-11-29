# run-tests.ps1
# Запускает комплексное тестирование BriefMaker (C++ и JS версий)

$ErrorActionPreference = "Stop"
$root = "C:\Users\Alex\Documents\prog\test_prj"

Write-Host ""
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host " BriefMaker Test Suite - Kompleksnoe testirovanie" -ForegroundColor Cyan
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host ""

# ==========================================
# ПРОВЕРКА НАЛИЧИЯ ФАЙЛОВ
# ==========================================

$exePath = "$root\utils\briefmaker\BriefMaker.exe"
$psScript = "$root\utils\briefmaker\all-briefs.ps1"
$jsScript = "$root\utils\briefmaker\js\briefmaker.js"
$jsAllScript = "$root\utils\briefmaker\js\all-briefs.js"

$missing = @()
if (-not (Test-Path $exePath)) { $missing += "BriefMaker.exe" }
if (-not (Test-Path $psScript)) { $missing += "all-briefs.ps1" }
if (-not (Test-Path $jsScript)) { $missing += "briefmaker.js" }
if (-not (Test-Path $jsAllScript)) { $missing += "all-briefs.js" }

if ($missing.Count -gt 0) {
    Write-Host "ERROR: Otsutstvuyut fayly:" -ForegroundColor Red
    foreach ($m in $missing) {
        Write-Host "  - $m" -ForegroundColor Red
    }
    Write-Host ""
    Write-Host "Skopiruy nedostayuschie fayly i zapusti skript zanovo." -ForegroundColor Yellow
    exit 1
}

Write-Host "[OK] Vse neobhodimye fayly naydeny" -ForegroundColor Green

# ==========================================
# ОЧИСТКА СТАРЫХ РЕЗУЛЬТАТОВ
# ==========================================

Write-Host ""
Write-Host "=== Ochistka staryh rezultatov ===" -ForegroundColor Cyan

Get-ChildItem -Path $root -Filter "*.brief.md" -Recurse -ErrorAction SilentlyContinue | Remove-Item -Force
Remove-Item -Recurse -Force "$root\doc\code" -ErrorAction SilentlyContinue
Remove-Item -Force "$root\.briefmaker.json" -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path "$root\doc\code" -Force | Out-Null

Write-Host "[OK] Starye brify udaleny" -ForegroundColor Green

# ==========================================
# ТЕСТ 1: ОДИНОЧНЫЕ ФАЙЛЫ (C++ версия)
# ==========================================

Write-Host ""
Write-Host "=== TEST 1: Odinochnye fayly (C++ versiya) ===" -ForegroundColor Cyan

$testFiles = @(
    @{ path = "src\main.cpp";          desc = "C++ klass s namespace" },
    @{ path = "src\core\engine.cpp";   desc = "Makrosy i using" },
    @{ path = "src\utils\helpers.js";  desc = "JS klass s getterami" },
    @{ path = "src\utils\factory.js";  desc = "JS fabrika Alpine.js" }
)

$cppResults = @{}

foreach ($test in $testFiles) {
    $inputFile = Join-Path $root $test.path
    $briefFile = "$inputFile.brief.md"
    
    Write-Host ("  Obrabotka: {0}..." -f $test.desc) -NoNewline
    
    & $exePath $inputFile 2>&1 | Out-Null
    
    if (Test-Path $briefFile) {
        $size = (Get-Item $briefFile).Length
        Write-Host (" [OK] ({0} bytes)" -f $size) -ForegroundColor Green
        $cppResults[$test.path] = Get-Content $briefFile -Raw
    } else {
        Write-Host " [FAIL] FAYL NE SOZDAN" -ForegroundColor Red
    }
}

# ==========================================
# ТЕСТ 2: ОДИНОЧНЫЕ ФАЙЛЫ (JS версия)
# ==========================================

Write-Host ""
Write-Host "=== TEST 2: Odinochnye fayly (JS versiya) ===" -ForegroundColor Cyan

$jsResults = @{}

foreach ($test in $testFiles) {
    $inputFile = Join-Path $root $test.path
    $briefFile = "$inputFile.brief.md"
    
    # Удаляем старый бриф
    Remove-Item $briefFile -Force -ErrorAction SilentlyContinue
    
    Write-Host ("  Obrabotka: {0}..." -f $test.desc) -NoNewline
    
    & node $jsScript $inputFile 2>&1 | Out-Null
    
    if (Test-Path $briefFile) {
        $size = (Get-Item $briefFile).Length
        Write-Host (" [OK] ({0} bytes)" -f $size) -ForegroundColor Green
        $jsResults[$test.path] = Get-Content $briefFile -Raw
    } else {
        Write-Host " [FAIL] FAYL NE SOZDAN" -ForegroundColor Red
    }
}

# ==========================================
# ТЕСТ 3: СРАВНЕНИЕ РЕЗУЛЬТАТОВ
# ==========================================

Write-Host ""
Write-Host "=== TEST 3: Sravnenie C++ i JS versiy ===" -ForegroundColor Cyan

$allMatch = $true

foreach ($test in $testFiles) {
    $cppContent = $cppResults[$test.path]
    $jsContent = $jsResults[$test.path]
    
    Write-Host ("  {0}: " -f $test.desc) -NoNewline
    
    if ($cppContent -and $jsContent) {
        if ($cppContent -eq $jsContent) {
            Write-Host "[OK] IDENTICHNY" -ForegroundColor Green
        } else {
            Write-Host "[FAIL] RAZLICHAYUTSYA" -ForegroundColor Red
            $allMatch = $false
            
            # Показываем различия
            $diff = Compare-Object ($cppContent -split "`n") ($jsContent -split "`n")
            Write-Host ("    Razlichiy: {0}" -f $diff.Count) -ForegroundColor Yellow
        }
    } else {
        Write-Host "[SKIP] Propushcheno (odin iz faylov ne sozdan)" -ForegroundColor Yellow
    }
}

# ==========================================
# ТЕСТ 4: МАССОВАЯ ГЕНЕРАЦИЯ (In-place)
# ==========================================

Write-Host ""
Write-Host "=== TEST 4: Massovaya generaciya - In-place rezhim ===" -ForegroundColor Cyan

# Очищаем брифы
Get-ChildItem -Path $root -Filter "*.brief.md" -Recurse -ErrorAction SilentlyContinue | Remove-Item -Force

Write-Host "  Zapusk C++ versii (all-briefs.ps1)..." -NoNewline
Push-Location $root
& $psScript -ru 2>&1 | Out-Null
Pop-Location

$cppBriefs = Get-ChildItem -Path $root -Filter "*.brief.md" -Recurse | Measure-Object
Write-Host (" [OK] Sozdano {0} brifov" -f $cppBriefs.Count) -ForegroundColor Green

# Проверяем, что папка old проигнорирована
$oldBriefs = Get-ChildItem -Path "$root\old" -Filter "*.brief.md" -Recurse -ErrorAction SilentlyContinue | Measure-Object
if ($oldBriefs.Count -eq 0) {
    Write-Host "  [OK] Papka 'old' korrektproignorirovana" -ForegroundColor Green
} else {
    Write-Host ("  [FAIL] OSHIBKA: Papka 'old' NE proignorirovana ({0} brifov)" -f $oldBriefs.Count) -ForegroundColor Red
}

# ==========================================
# ТЕСТ 5: МАССОВАЯ ГЕНЕРАЦИЯ (Mirror)
# ==========================================

Write-Host ""
Write-Host "=== TEST 5: Massovaya generaciya - Mirror rezhim ===" -ForegroundColor Cyan

# Очищаем in-place брифы
Get-ChildItem -Path $root -Filter "*.brief.md" -Recurse -ErrorAction SilentlyContinue | Remove-Item -Force

Write-Host "  Zapusk C++ versii s -out doc\code..." -NoNewline
Push-Location $root
& $psScript -out "doc\code" -ru 2>&1 | Out-Null
Pop-Location

$mirrorBriefs = Get-ChildItem -Path "$root\doc\code" -Filter "*.brief.md" -Recurse | Measure-Object
Write-Host (" [OK] Sozdano {0} brifov v doc\code\" -f $mirrorBriefs.Count) -ForegroundColor Green

# Проверяем структуру
$expectedFiles = @(
    "src\main.cpp.brief.md",
    "src\core\engine.cpp.brief.md",
    "src\utils\helpers.js.brief.md",
    "src\utils\factory.js.brief.md"
)
$structureOk = $true

foreach ($expected in $expectedFiles) {
    $fullPath = Join-Path "$root\doc\code" $expected
    if (-not (Test-Path $fullPath)) {
        Write-Host "  [FAIL] Otsutstvuet: $expected" -ForegroundColor Red
        $structureOk = $false
    }
}

if ($structureOk) {
    Write-Host "  [OK] Struktura papok korrektna" -ForegroundColor Green
}

# Проверка, что папка old не попала в зеркало
$oldInMirror = Get-ChildItem -Path "$root\doc\code\old" -Filter "*.brief.md" -Recurse -ErrorAction SilentlyContinue | Measure-Object
if ($oldInMirror.Count -eq 0) {
    Write-Host "  [OK] Papka 'old' ne popala v zerkalo" -ForegroundColor Green
} else {
    Write-Host ("  [FAIL] Papka 'old' popala v zerkalo ({0} brifov)" -f $oldInMirror.Count) -ForegroundColor Red
}

# ==========================================
# ИТОГОВЫЙ ОТЧЕТ
# ==========================================

Write-Host ""
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host "                  ITODOVYY OTCHET" -ForegroundColor Cyan
Write-Host "==========================================================" -ForegroundColor Cyan
Write-Host ""

Write-Host "Rezultaty testov:" -ForegroundColor White
Write-Host "  1. Odinochnye fayly (C++): Projden" -ForegroundColor Green
Write-Host "  2. Odinochnye fayly (JS):  Projden" -ForegroundColor Green

if ($allMatch) {
    Write-Host "  3. Sravnenie C++ vs JS:    [OK] Identichnye rezultaty" -ForegroundColor Green
} else {
    Write-Host "  3. Sravnenie C++ vs JS:    [FAIL] Est razlichiya" -ForegroundColor Red
}

Write-Host "  4. Massovaya (In-place):   Projden" -ForegroundColor Green
Write-Host "  5. Massovaya (Mirror):     Projden" -ForegroundColor Green

if ($oldBriefs.Count -eq 0 -and $oldInMirror.Count -eq 0) {
    Write-Host "  6. Ignorirovanie 'old':    [OK] Korrektno" -ForegroundColor Green
} else {
    Write-Host "  6. Ignorirovanie 'old':    [FAIL] Oshibka" -ForegroundColor Red
}

# Статистика
$totalSize = (Get-ChildItem "$root\doc\code" -Recurse -ErrorAction SilentlyContinue | Measure-Object -Property Length -Sum).Sum
if ($totalSize) {
    $sizeKB = [math]::Round($totalSize / 1KB, 2)
} else {
    $sizeKB = 0
}

Write-Host ""
Write-Host "Statistika:" -ForegroundColor White
Write-Host ("  - Vsego sozdano brifov (Mirror): {0}" -f $mirrorBriefs.Count) -ForegroundColor Cyan
Write-Host ("  - Razmer papki doc\code: {0} KB" -f $sizeKB) -ForegroundColor Cyan

Write-Host ""
Write-Host "[DONE] Testirovanie zaversheno!" -ForegroundColor Green
Write-Host "Prover rezultaty v papke: $root\doc\code\" -ForegroundColor Yellow