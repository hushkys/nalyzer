#Requires -Version 5.1
param(
    [string]$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
)

$isccPaths = @(
    "C:\Program Files (x86)\Inno Setup 6\ISCC.exe",
    "C:\Program Files\Inno Setup 6\ISCC.exe",
    "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
)

$iscc = $null
foreach ($path in $isccPaths) {
    if (Test-Path $path) {
        $iscc = $path
        break
    }
}

if (-not $iscc) {
    Write-Host "[ERROR] Inno Setup 6 (ISCC.exe) not found!" -ForegroundColor Red
    Write-Host "Please install Inno Setup 6 from https://jrsoftware.org/isdl.php" -ForegroundColor Yellow
    exit 1
}

$issFile = Join-Path $RepoRoot "installer\NalyzerSetup.iss"
if (-not (Test-Path $issFile)) {
    Write-Host "[ERROR] Missing $issFile" -ForegroundColor Red
    exit 1
}

$outDir = Join-Path $RepoRoot "output"
if (-not (Test-Path $outDir)) {
    New-Item -ItemType Directory -Force -Path $outDir | Out-Null
}

Write-Host "Building installer with Inno Setup..." -ForegroundColor Cyan
& $iscc $issFile
if ($LASTEXITCODE -ne 0) {
    Write-Host "[ERROR] Inno Setup build failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

Write-Host "[OK] Installer successfully built in output\NalyzerPlus-Installer.exe" -ForegroundColor Green
exit 0
