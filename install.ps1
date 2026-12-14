Write-Host "Installing the .bc programming language..." -ForegroundColor Cyan

# 1. Maak de installatiemap en libs-map aan
$installDir = "C:\bc"
$libsDir = "C:\bc\libs"
New-Item -ItemType Directory -Force -Path $installDir | Out-Null
New-Item -ItemType Directory -Force -Path $libsDir | Out-Null

# 2. Check of GCC op de pc staat; zo niet, installeer het automatisch
if (!(Get-Command gcc -ErrorAction SilentlyContinue)) {
    Write-Host "GCC compiler not found. Installing GCC automatically..." -ForegroundColor Yellow
    winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT --accept-source-agreements --accept-package-agreements
}

# 3. Download bc.exe en de standaard time_lib van jouw GitHub
$repo = "https://github.com"
$raw = "https://githubusercontent.com"

Invoke-WebRequest -Uri "$repo/bc.exe" -OutFile "$installDir\bc.exe"
Invoke-WebRequest -Uri "$raw/time_lib.h" -OutFile "$libsDir\time_lib.h"
Invoke-WebRequest -Uri "$raw/time_lib.c" -OutFile "$libsDir\time_lib.c"

# 4. Voeg C:\bc toe aan het Windows PATH
$userPath = [Environment]::GetEnvironmentVariable("Path", "User")
if ($userPath -notlike "*$installDir*") {
    [Environment]::SetEnvironmentVariable("Path", "$userPath;$installDir", "User")
}

Write-Host "Success! Restart your terminal and run: bc run index.bc" -ForegroundColor Green
