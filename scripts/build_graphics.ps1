# Build only. The project protection script still blocks upload and erase.
$projectRoot = Split-Path -Parent $PSScriptRoot
$env:PATH = (Join-Path $projectRoot '.tools\mingit\cmd') + ';' + $env:PATH
$env:PYTHONUTF8 = '1'
$env:PYTHONIOENCODING = 'utf-8'
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run --project-dir $projectRoot -e graphics_test
exit $LASTEXITCODE
