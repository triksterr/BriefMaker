param(
    [string]$Config = "Debug"
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Definition
$root = (Resolve-Path (Join-Path $scriptDir "..")).Path
$buildDir = Join-Path $root "build"
$exeCandidates = @(
    (Join-Path $buildDir "$Config\BriefMaker.exe"),
    (Join-Path $buildDir "BriefMaker.exe")
)
$exe = $exeCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $exe) {
    Write-Host "[FAIL] BriefMaker.exe not found in $buildDir ($Config)" -ForegroundColor Red
    exit 1
}

$jsEntry = Join-Path $root "js\briefmaker.js"
$nodeModules = Join-Path $root "js\node_modules"
$tmpRoot = Join-Path $buildDir "test_tmp"
if (Test-Path $tmpRoot) { Remove-Item -Path $tmpRoot -Recurse -Force }
New-Item -ItemType Directory -Path $tmpRoot -Force | Out-Null

$passed = 0
$failed = 0

function Invoke-Check {
    param([string]$Name, [scriptblock]$Action)
    try {
        & $Action
        if ($LASTEXITCODE -ne 0) {
            throw "exit code $LASTEXITCODE"
        }
        Write-Host "[PASS] $Name"
        $script:passed++
    } catch {
        Write-Host "[FAIL] $Name : $($_.Exception.Message)" -ForegroundColor Red
        $script:failed++
    }
}

Invoke-Check "C++ version generates brief" {
    $outDir = Join-Path $tmpRoot "cpp"
    New-Item -ItemType Directory -Path $outDir -Force | Out-Null
    & $exe (Join-Path $root "tests\test_comments.cpp") ($outDir + "\") -ru | Out-Null
    if ($LASTEXITCODE -ne 0) { return }
    $brief = Join-Path $outDir "test_comments.cpp.brief.md"
    if (-not (Test-Path $brief)) { throw "brief not created" }
    $text = Get-Content $brief -Raw -Encoding UTF8
    if ($text -notmatch "Файл: test_comments\.cpp") { throw "unexpected brief header" }
}

Invoke-Check "JS version generates brief" {
    if (-not (Test-Path $jsEntry)) { throw "js/briefmaker.js not found" }
    if (-not (Test-Path $nodeModules)) { throw "js/node_modules not found (run npm install)" }
    $outDir = Join-Path $tmpRoot "js"
    New-Item -ItemType Directory -Path $outDir -Force | Out-Null
    Push-Location $root
    try {
        & node $jsEntry (Join-Path $root "tests\test_comments.cpp") ($outDir + "\") -ru | Out-Null
    } finally {
        Pop-Location
    }
    if ($LASTEXITCODE -ne 0) { return }
    $brief = Join-Path $outDir "test_comments.cpp.brief.md"
    if (-not (Test-Path $brief)) { throw "brief not created" }
    $text = Get-Content $brief -Raw -Encoding UTF8
    if ($text -notmatch "Файл: test_comments\.cpp") { throw "unexpected brief header" }
}

function Assert-TextEqual {
    param(
        [string]$ActualPath,
        [string]$ExpectedPath,
        [string]$Label
    )
    if (-not (Test-Path $ActualPath)) { throw "${Label}: actual file not found: $ActualPath" }
    if (-not (Test-Path $ExpectedPath)) { throw "${Label}: expected file not found: $ExpectedPath" }
    $actualText = [System.IO.File]::ReadAllText($ActualPath, [System.Text.Encoding]::UTF8)
    $expectedText = [System.IO.File]::ReadAllText($ExpectedPath, [System.Text.Encoding]::UTF8)
    if ($actualText -cne $expectedText) {
        $a = $actualText -split "`r?`n"
        $e = $expectedText -split "`r?`n"
        $max = [Math]::Max($a.Count, $e.Count)
        $diffLine = -1
        $expLine = ""
        $actLine = ""
        for ($i = 0; $i -lt $max; $i++) {
            $al = if ($i -lt $a.Count) { $a[$i] } else { "<EOF>" }
            $el = if ($i -lt $e.Count) { $e[$i] } else { "<EOF>" }
            if ($al -cne $el) {
                $diffLine = $i + 1
                $expLine = $el
                $actLine = $al
                break
            }
        }
        throw "${Label}: mismatch with $ExpectedPath (first diff line $diffLine): expected '$expLine', actual '$actLine'; actual file: $ActualPath"
    }
}

$casesDir = Join-Path $root "tests\cases"
$expectedDir = Join-Path $root "tests\expected"
$goldenOutRoot = Join-Path $tmpRoot "golden"
if (Test-Path $casesDir) {
    $cases = Get-ChildItem -Path $casesDir -Recurse -File |
        Where-Object { $_.Extension -in @(".h", ".cpp", ".js") } |
        Sort-Object FullName
    foreach ($case in $cases) {
        $rel = $case.FullName.Substring($casesDir.Length + 1)
        foreach ($lang in @("en", "ru")) {
            Invoke-Check "Golden C++ [$lang] $rel" {
                $actual = Join-Path (Join-Path $goldenOutRoot $lang) ($rel + ".brief.md")
                $actualDir = Split-Path $actual -Parent
                New-Item -ItemType Directory -Path $actualDir -Force | Out-Null
                $argsList = @($case.FullName, $actual)
                if ($lang -eq "ru") { $argsList += "-ru" }
                & $exe @argsList | Out-Null
                if ($LASTEXITCODE -ne 0) { throw "BriefMaker exit code $LASTEXITCODE" }
                $expected = Join-Path (Join-Path $expectedDir $lang) ($rel + ".brief.md")
                Assert-TextEqual $actual $expected "expected"
            }
            Invoke-Check "Parity JS/C++ [$lang] $rel" {
                if (-not (Test-Path $jsEntry)) { throw "js/briefmaker.js not found" }
                if (-not (Test-Path $nodeModules)) { throw "js/node_modules not found (run npm install)" }
                $actualJs = Join-Path (Join-Path $goldenOutRoot "js_$lang") ($rel + ".brief.md")
                $actualJsDir = Split-Path $actualJs -Parent
                New-Item -ItemType Directory -Path $actualJsDir -Force | Out-Null
                $argsList = @($jsEntry, $case.FullName, $actualJs)
                if ($lang -eq "ru") { $argsList += "-ru" }
                & node @argsList | Out-Null
                if ($LASTEXITCODE -ne 0) { throw "JS BriefMaker exit code $LASTEXITCODE" }
                $expected = Join-Path (Join-Path $expectedDir $lang) ($rel + ".brief.md")
                $actualCpp = Join-Path (Join-Path $goldenOutRoot $lang) ($rel + ".brief.md")
                Assert-TextEqual $actualJs $expected "JS expected"
                Assert-TextEqual $actualJs $actualCpp "JS/C++ parity"
            }
        }
    }
}

Invoke-Check "OpenCode config is valid JSON" {
    $cfg = Join-Path $root ".opencode\opencode.json"
    if (-not (Test-Path $cfg)) { throw ".opencode/opencode.json not found" }
    $null = Get-Content $cfg -Raw -Encoding UTF8 | ConvertFrom-Json
}

Invoke-Check "BriefMaker config is valid JSON" {
    $cfg = Join-Path $root ".briefmaker.json"
    if (-not (Test-Path $cfg)) { throw ".briefmaker.json not found" }
    $null = Get-Content $cfg -Raw -Encoding UTF8 | ConvertFrom-Json
}

Write-Host "Tests passed: $passed, failed: $failed"
if ($failed -ne 0) { exit 1 }
exit 0
