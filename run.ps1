# Check if compressor executable exists
if (-not (Test-Path "compressor.exe")) {
    Write-Host "Compressor executable not found. Compiling..."
    g++ -std=c++17 -O3 -Wall -Wextra -o compressor main.cpp huffman.cpp
    if ($LASTEXITCODE -ne 0) {
        Write-Error "Compilation failed."
        exit 1
    }
    Write-Host "Compilation successful."
}

# Run the compressor
# If arguments are passed, forward them.
# Otherwise, it runs in interactive mode by default.

if ($args.Count -gt 0) {
    .\compressor.exe $args
} else {
    .\compressor.exe
}
