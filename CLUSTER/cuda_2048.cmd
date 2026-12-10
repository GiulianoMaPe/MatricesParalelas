@echo off
call "%~dp0cuda_cluster.cmd" 2048 %*
exit /b %errorlevel%
