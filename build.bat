@echo off
rem DreamSDK の bash で make を実行する（引数: all / clean / run など）
setlocal
set MSYSTEM=MSYS
"C:\DreamSDK\usr\bin\bash.exe" -lc "cd '%~dp0' && make %*"
endlocal
