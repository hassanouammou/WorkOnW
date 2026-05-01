$ErrorActionPreference = 'Stop'

$root = Join-Path $env:TEMP "workonw-e2e"
$src = Join-Path $root "src"
$w = Join-Path $root "WReg"
$clr = Join-Path $root "WReg_CLR"

if (Test-Path $root) { Remove-Item -Recurse -Force $root }
New-Item -ItemType Directory -Path $src | Out-Null
New-Item -ItemType Directory -Path $w | Out-Null
New-Item -ItemType Directory -Path $clr | Out-Null

# Build binaries
& gcc cpw.c config.c -o bin/cpw.exe
& gcc movw.c config.c -o bin/movw.exe
& gcc listw.c config.c -o bin/listw.exe
& gcc clrw.c config.c -o bin/clrw.exe
& gcc configw.c config.c -o bin/configw.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation failed" }

# Configure paths
& .\bin\configw.exe $w $clr
if ($LASTEXITCODE -ne 0) { throw "configw failed" }

# Prepare test data
Set-Content -Path (Join-Path $src "a.txt") -Value "alpha"
Set-Content -Path (Join-Path $src "b.txt") -Value "beta"
New-Item -ItemType Directory -Path (Join-Path $src "dir1") | Out-Null
Set-Content -Path (Join-Path $src "dir1\nested.txt") -Value "nested"

Write-Host "[TEST] cpw file"
& .\bin\cpw.exe (Join-Path $src "a.txt")
if ($LASTEXITCODE -ne 0) { throw "cpw file failed" }
if (-not (Test-Path (Join-Path $w "a.txt"))) { throw "cpw file missing in W_DIR" }

Write-Host "[TEST] cpw dir"
& .\bin\cpw.exe (Join-Path $src "dir1")
if ($LASTEXITCODE -ne 0) { throw "cpw dir failed" }
if (-not (Test-Path (Join-Path $w "dir1\nested.txt"))) { throw "cpw dir missing nested file" }

Write-Host "[TEST] movw file"
& .\bin\movw.exe (Join-Path $src "b.txt")
if ($LASTEXITCODE -ne 0) { throw "movw file failed" }
if (-not (Test-Path (Join-Path $w "b.txt"))) { throw "movw result missing in W_DIR" }
if (Test-Path (Join-Path $src "b.txt")) { throw "movw source still exists" }

Write-Host "[TEST] listw"
$listOut = & .\bin\listw.exe
if ($LASTEXITCODE -ne 0) { throw "listw failed" }
if (-not ($listOut -match "a.txt")) { throw "listw missing a.txt" }
if (-not ($listOut -match "b.txt")) { throw "listw missing b.txt" }
if (-not ($listOut -match "dir1")) { throw "listw missing dir1" }

Write-Host "[TEST] clrw soft (move to CLRW_DIR)"
& .\bin\clrw.exe
if ($LASTEXITCODE -ne 0) { throw "clrw soft failed" }
$wItems = Get-ChildItem -Force -ErrorAction Stop $w
if ($wItems.Count -ne 0) { throw "W_DIR not empty after soft clear" }
if (-not (Test-Path (Join-Path $clr "a.txt"))) { throw "a.txt not moved to CLRW_DIR" }
if (-not (Test-Path (Join-Path $clr "b.txt"))) { throw "b.txt not moved to CLRW_DIR" }
if (-not (Test-Path (Join-Path $clr "dir1\nested.txt"))) { throw "dir1 not moved to CLRW_DIR" }

Write-Host "[TEST] clrw hard delete"
Set-Content -Path (Join-Path $w "to_delete.txt") -Value "tmp"
& .\bin\clrw.exe --delete
if ($LASTEXITCODE -ne 0) { throw "clrw hard failed" }
if (Test-Path (Join-Path $w "to_delete.txt")) { throw "hard delete did not remove file" }

Write-Host "All tests passed."
Write-Host "W_DIR=$w"
Write-Host "CLRW_DIR=$clr"
