# Puts the installer of LLVM $env:LLVM_VERSION into llvm-installer, unless the cache left it there, and prints its path.
# Stops when it is not the file whose digest cmake/settings/tools.cmake has.
$ErrorActionPreference = "Stop"
$name = "LLVM-$env:LLVM_VERSION-win64.exe"
$exe = "llvm-installer/$name"
if (-not (Test-Path $exe)) {
    New-Item -ItemType Directory -Force llvm-installer | Out-Null
    $release = "https://github.com/llvm/llvm-project/releases/download/llvmorg-$env:LLVM_VERSION"
    Invoke-WebRequest "$release/$name" -OutFile $exe
}
$digest = (Get-FileHash -Algorithm SHA256 $exe).Hash
if ($digest -ne $env:LLVM_SHA256) {
    # -ne takes both cases of the letters as one
    throw "$name has the SHA-256 $digest, and cmake/settings/tools.cmake names '$env:LLVM_SHA256'"
}
$exe
