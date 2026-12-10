@echo off
setlocal
pushd "%~dp0" || exit /b 1
wsl.exe -d Ubuntu-24.04 -- python3 ./cuda_cluster.py %*
set "estado=%errorlevel%"
popd
exit /b %estado%
