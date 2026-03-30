# convert_to_bmp.ps1
# Use System.Drawing to properly convert PNG files to true BMP files for Inno Setup.

Add-Type -AssemblyName System.Drawing

$files = @(
    "installer_wizard.bmp",
    "installer_header.bmp"
)

foreach ($f in $files) {
    if (Test-Path $f) {
        Write-Host "Converting $f to true BMP..."
        # We rename it back to .png first to let System.Drawing know the true format
        Rename-Item $f "$f.png" -Force
        $bmp = [System.Drawing.Image]::FromFile("$f.png")
        $bmp.Save($f, [System.Drawing.Imaging.ImageFormat]::Bmp)
        $bmp.Dispose()
        Remove-Item "$f.png" -Force
        Write-Host "Success: $f is now a true BMP."
    } else {
        Write-Host "Warning: $f not found."
    }
}
