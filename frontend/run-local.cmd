@echo off
setlocal

cd /d "%~dp0"

if not exist ".env" (
    > ".env" echo VITE_API_BASE_URL=http://localhost:8080
)

if not exist "node_modules" (
    call npm.cmd install
    if errorlevel 1 exit /b 1
)

call npm.cmd run dev
