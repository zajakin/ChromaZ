$ErrorActionPreference = 'Stop'

# Portable ChromaZ: the ZIP archive from the GitHub release is unpacked into the tools folder of
# the package (lib\chromaz.portable\tools\ChromaZ).
$toolsDir = Split-Path -Parent $MyInvocation.MyCommand.Definition

$packageArgs = @{
  packageName    = 'chromaz.portable'
  unzipLocation  = $toolsDir
  url64bit       = '[[URL64]]'
  checksum64     = '[[CHECKSUM]]'
  checksumType64 = 'sha256'
}

Install-ChocolateyZipPackage @packageArgs

$appDir = Join-Path $toolsDir 'ChromaZ'
$exe = Join-Path $appDir 'ChromaZ.exe'
if (-not (Test-Path $exe)) { throw "ChromaZ.exe was not found in the archive." }

# GUI program: the shim must not wait until the window is closed.
New-Item -ItemType File -Path "$exe.gui" -Force | Out-Null

# Only ChromaZ.exe goes to PATH: other executables in the archive (if any) get no shim.
Get-ChildItem -Path $appDir -Filter '*.exe' -Recurse |
  Where-Object { $_.FullName -ne $exe } |
  ForEach-Object { New-Item -ItemType File -Path "$($_.FullName).ignore" -Force | Out-Null }

# The lib folder of Chocolatey is not writable for users and is replaced on upgrade, so the
# settings must stay in the user profile: remove the portable marker.
Remove-Item -Path (Join-Path $appDir 'ChromaZ.portable') -Force -ErrorAction SilentlyContinue
