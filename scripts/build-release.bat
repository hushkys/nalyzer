@echo off
setlocal EnableDelayedExpansion

REM ============================================================
REM  Nalyzer+ — frontend + backend + Inno Setup
REM  Vyžaduje Inno Setup 6: https://jrsoftware.org/isdl.php
REM  output\: NalyzerPlus-Installer.exe
REM ============================================================

cd /d "%~dp0.." || exit /b 1
set "ROOT=%CD%"

echo.
echo ============================================================
echo   Nalyzer+ release build
echo   Root: %ROOT%
echo ============================================================
echo.

if not exist "backend\CMakeLists.txt" (
    echo [ERROR] Missing backend\CMakeLists.txt — restore it from repo or backup.
    pause
    exit /b 1
)
if not exist "backend\src\main.cpp" (
    echo [ERROR] Missing backend\src — C++ sources incomplete.
    pause
    exit /b 1
)

echo [1/4] npm install + vite build...
cd frontend || exit /b 1
call npm install --no-fund --no-audit
if errorlevel 1 goto :fail
call npm run build
if errorlevel 1 goto :fail
cd ..

echo [2/4] frontend dist -^> backend\public (soucast npm run build^)...

echo [3/4] C++ backend (CMake)...

set "VCVARS="
for %%v in (
    "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
) do if exist %%~v set "VCVARS=%%~v"

if not defined VCVARS (
    echo [ERROR] vcvars64.bat not found. Install VS 2022 C++ build tools.
    echo https://visualstudio.microsoft.com/visual-cpp-build-tools/
    goto :fail
)

call "!VCVARS!" >nul 2>&1
cd backend || goto :fail
if not exist "build" mkdir build
cmake -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release -B build -S .
if errorlevel 1 (
    echo [ERROR] cmake failed. See backend\build\CMakeFiles\CMakeOutput.log
    cd ..
    goto :fail
)
cmake --build build --config Release
if errorlevel 1 (
    echo [ERROR] compile/link failed.
    cd ..
    goto :fail
)
cd ..

if not exist "backend\build\nalyzer_backend.exe" (
    echo [ERROR] missing backend\build\nalyzer_backend.exe
    goto :fail
)

echo [4/4] Inno Setup (Windows installer^)...

if not exist "output" mkdir output

powershell -NoProfile -ExecutionPolicy Bypass -File "%ROOT%\scripts\build-inno.ps1" -RepoRoot "%ROOT%"
if errorlevel 1 goto :fail

echo.
echo ============================================================
echo   OK - output\NalyzerPlus-Installer.exe
echo ============================================================
echo.
explorer "%ROOT%\output"
pause
exit /b 0

:fail
echo.
echo [FAILED] Fix the error above, then run again.
pause
exit /b 1
