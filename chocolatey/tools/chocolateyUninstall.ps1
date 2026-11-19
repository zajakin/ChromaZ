$ErrorActionPreference = 'Stop'

$installDir = "$env:ProgramFiles\ChromaZ"
$uninstaller = Join-Path $installDir "uninstall.exe"

if (Test-Path $uninstaller) {
  $packageArgs = @{
    packageName = 'chromaz'
    fileType    = 'exe'
    silentArgs  = "/S _?=$installDir"
    file        = $uninstaller
  }
  Uninstall-ChocolateyPackage @packageArgs

  # With _?= NSIS runs the uninstaller in place and removes neither uninstall.exe nor the install folder.
  if (Test-Path $installDir) {
    Remove-Item -Path $installDir -Recurse -Force -ErrorAction SilentlyContinue
  }
} else {
  Write-Warning "Uninstaller not found at $uninstaller"
}
