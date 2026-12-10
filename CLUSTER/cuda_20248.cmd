@echo off
call "%~dp0cuda_cluster.cmd" 20248 %*
exit /b %errorlevel%
