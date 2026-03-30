Add-Type -AssemblyName System.Drawing

$sourcePath = "C:\Users\hushkyss\.gemini\antigravity\brain\c6bd9723-7af4-4aa2-bb41-a9213d3462fa\nalyzer_icon_1774610150394.png"
$outputPath = "C:\Users\hushkyss\Desktop\nalyzer+\nalyzer.ico"

$source = [System.Drawing.Bitmap]::new($sourcePath)

# Create a single 32x32 ICO
$bmp32 = New-Object System.Drawing.Bitmap($source, 32, 32)
$pngStream = New-Object System.IO.MemoryStream
$bmp32.Save($pngStream, [System.Drawing.Imaging.ImageFormat]::Png)
$pngBytes = $pngStream.ToArray()

$fs = New-Object System.IO.FileStream($outputPath, [System.IO.FileMode]::Create)
$bw = New-Object System.IO.BinaryWriter($fs)

# ICO header
$bw.Write([uint16]0)    # reserved
$bw.Write([uint16]1)    # ICO type
$bw.Write([uint16]1)    # 1 image

# ICONDIRENTRY
$bw.Write([byte]32)     # width
$bw.Write([byte]32)     # height
$bw.Write([byte]0)      # no palette
$bw.Write([byte]0)      # reserved
$bw.Write([uint16]1)    # planes
$bw.Write([uint16]32)   # bpp
$bw.Write([uint32]$pngBytes.Length) # data size
$bw.Write([uint32]22)   # offset (6 header + 16 entry)

# PNG data
$bw.Write($pngBytes)

$bw.Close()
$fs.Close()
$pngStream.Dispose()
$bmp32.Dispose()
$source.Dispose()

$info = Get-Item $outputPath
Write-Host "ICO created: $($info.Length) bytes"
