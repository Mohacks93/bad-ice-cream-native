@echo off
setlocal
cd /d "%~dp0"
set BIC_STATS=1
start "" /wait "%~dp0BadIceCream.exe"
