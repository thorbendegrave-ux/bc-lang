Write-Host "Installing the .bc programming language..." -ForegroundColor Cyan

$installDir = "C:\bc"
$libsDir = "C:\bc\libs"
New-Item -ItemType Directory -Force -Path $installDir | Out-Null
New-Item -ItemType Directory -Force -Path $libsDir | Out-Null

if (!(Get-Command gcc -ErrorAction SilentlyContinue)) {
    Write-Host "GCC compiler not found. Installing GCC automatically..." -ForegroundColor Yellow
    # Ververs het PATH direct na installatie van GCC
    $env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")

    winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT --accept-source-agreements --accept-package-agreements
}

$user = "thorbendegrave-ux"
$repo = "https://github." + "com/" + $user + "/bc-lang/releases/latest/download"
$raw  = "https://raw.githubusercontent." + "com/" + $user + "/bc-lang/main"

Invoke-WebRequest -Uri "$repo/bc.exe" -OutFile "$installDir\bc.exe"
Invoke-WebRequest -Uri "$raw/time_lib.h" -OutFile "$libsDir\time_lib.h"
Invoke-WebRequest -Uri "$raw/time_lib.c" -OutFile "$libsDir\time_lib.c"

$userPath = [Environment]::GetEnvironmentVariable("Path", "User")
if ($userPath -notlike "*$installDir*") {
    [Environment]::SetEnvironmentVariable("Path", "$userPath;$installDir", "User")
}

Write-Host "Success! Restart your terminal and run: bc run index.bc" -ForegroundColor Green
