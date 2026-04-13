@echo off
setlocal

set "CMAKE_EXE=C:\Program Files\CMake\bin\cmake.exe"
set "VCPKG_TOOLCHAIN=%~dp0..\..\tools\vcpkg\scripts\buildsystems\vcpkg.cmake"

if not exist "%CMAKE_EXE%" (
    echo CMake was not found at "%CMAKE_EXE%".
    exit /b 1
)

if not exist "%VCPKG_TOOLCHAIN%" (
    echo vcpkg toolchain file was not found at "%VCPKG_TOOLCHAIN%".
    exit /b 1
)

"%CMAKE_EXE%" -S "%~dp0" -B "%~dp0build" -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE="%VCPKG_TOOLCHAIN%" -DVCPKG_TARGET_TRIPLET=x64-windows
if errorlevel 1 exit /b 1

"%CMAKE_EXE%" --build "%~dp0build" --config Release
if errorlevel 1 exit /b 1

"%~dp0build\Release\hostel_backend.exe"
