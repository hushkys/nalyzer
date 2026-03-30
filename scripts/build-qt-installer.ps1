param(
    [Parameter(Mandatory=$true)]
    [string]$RepoRoot
)

Write-Host "Building Qt-based Nalyzer+ installer..."

$InstallerScript = Join-Path $RepoRoot "installer\NalyzerQtSetup.iss"
$OutputDir = Join-Path $RepoRoot "output"

if (-not (Test-Path $InstallerScript)) {
    Write-Error "Installer script not found: $InstallerScript"
    exit 1
}

# Check if Inno Setup is available
$InnoSetupPath = Get-Command "iscc.exe" -ErrorAction SilentlyContinue
if (-not $InnoSetupPath) {
    # Try common installation paths
    $CommonPaths = @(
        "${env:ProgramFiles(x86)}\Inno Setup 6\iscc.exe",
        "${env:ProgramFiles}\Inno Setup 6\iscc.exe",
        "${env:ProgramFiles(x86)}\Inno Setup 5\iscc.exe",
        "${env:ProgramFiles}\Inno Setup 5\iscc.exe"
    )
    
    foreach ($Path in $CommonPaths) {
        if (Test-Path $Path) {
            $InnoSetupPath = $Path
            break
        }
    }
}

if (-not $InnoSetupPath) {
    Write-Error "Inno Setup not found. Please install Inno Setup 6 from https://jrsoftware.org/isdl.php"
    exit 1
}

Write-Host "Using Inno Setup at: $($InnoSetupPath.Source)"

# Build the installer
try {
    & $InnoSetupPath.Source "/Q" "/F"NalyzerPlus-Qt-Installer"" $InstallerScript
    
    if ($LASTEXITCODE -eq 0) {
        $InstallerPath = Join-Path $OutputDir "NalyzerPlus-Qt-Installer.exe"
        if (Test-Path $InstallerPath) {
            Write-Host "Installer created successfully: $InstallerPath"
            Write-Host "Size: $([math]::Round((Get-Item $InstallerPath).Length / 1MB, 2)) MB"
        } else {
            Write-Error "Installer not found at expected location"
            exit 1
        }
    } else {
        Write-Error "Inno Setup compilation failed with exit code: $LASTEXITCODE"
        exit 1
    }
}
catch {
    Write-Error "Failed to build installer: $($_.Exception.Message)"
    exit 1
}

Write-Host "Qt installer build completed successfully!"
