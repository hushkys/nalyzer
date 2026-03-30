@echo off
setlocal EnableDelayedExpansion

echo ========================================
echo   Nalyzer+ Qt 6.11 Professional Build
echo ========================================
echo.

REM --- KONFIGURACE CEST ---
set "QT_DIR=C:\Qt\6.11.0\mingw_64"
set "MINGW_DIR=C:\Qt\Tools\mingw1310_64"
set "CMAKE_EXE=C:\Program Files\CMake\bin\cmake.exe"
set "INNO_EXE=C:\Users\hushkyss\AppData\Local\Programs\Inno Setup 6\ISCC.exe"

if not exist "%QT_DIR%"    (echo ERROR: Qt nenalezen v %QT_DIR%    && pause && exit /b 1)
if not exist "%MINGW_DIR%" (echo ERROR: MinGW nenalezen v %MINGW_DIR% && pause && exit /b 1)
if not exist "%CMAKE_EXE%" (echo ERROR: CMake nenalezen               && pause && exit /b 1)
if not exist "%INNO_EXE%"  (echo ERROR: Inno Setup nenalezen          && pause && exit /b 1)

set "PATH=%QT_DIR%\bin;%MINGW_DIR%\bin;C:\Program Files\CMake\bin;%PATH%"

REM --- Zabit bezici procesy aby se uvolnily soubory ---
echo Zastavuji bezici instance...
taskkill /f /im analyzer_frontend.exe >nul 2>&1
taskkill /f /im nalyzer_backend.exe   >nul 2>&1
timeout /t 2 /nobreak >nul

REM =============================================
echo [0/3] Buildovani REACT FRONTENDU...
REM =============================================
cd /d "%~dp0frontend"
call npm run build:only
if %ERRORLEVEL% neq 0 (echo React Build FAILED && pause && exit /b 1)

REM Zkopirovat dist do backend/public
xcopy /e /y /i "%~dp0frontend\dist\*" "%~dp0backend\public\" >nul
echo React frontend zkopirovan do backend/public

REM =============================================
echo [1/3] Buildovani FRONTENDU...
REM =============================================
cd /d "%~dp0frontend"

REM Smazat build - ignorovat chyby zamcenych souboru
if exist build (
    rmdir /s /q build 2>nul
    if exist build (
        echo WARN: Nepodarilo se smazat cely build adresar, pokracuji...
    )
)
if not exist build mkdir build
cd build

"%CMAKE_EXE%" -G "MinGW Makefiles" ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCMAKE_PREFIX_PATH="%QT_DIR%" ^
    -DCMAKE_C_COMPILER="%MINGW_DIR%\bin\gcc.exe" ^
    -DCMAKE_CXX_COMPILER="%MINGW_DIR%\bin\g++.exe" ^
    -DCMAKE_MAKE_PROGRAM="%MINGW_DIR%\bin\mingw32-make.exe" ^
    .. 2>&1
if %ERRORLEVEL% neq 0 (echo Frontend CMake FAILED && pause && exit /b 1)

"%CMAKE_EXE%" --build . --config Release --parallel 8 2>&1
if %ERRORLEVEL% neq 0 (echo Frontend Build FAILED && pause && exit /b 1)

REM =============================================
echo.
echo [2/3] Buildovani BACKENDU...
REM =============================================
cd /d "%~dp0backend"

if exist build (
    rmdir /s /q build 2>nul
    if exist build echo WARN: Nepodarilo se smazat backend build, pokracuji...
)
if not exist build mkdir build
cd build

"%CMAKE_EXE%" -G "MinGW Makefiles" ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DCMAKE_C_COMPILER="%MINGW_DIR%\bin\gcc.exe" ^
    -DCMAKE_CXX_COMPILER="%MINGW_DIR%\bin\g++.exe" ^
    -DCMAKE_MAKE_PROGRAM="%MINGW_DIR%\bin\mingw32-make.exe" ^
    .. 2>&1
if %ERRORLEVEL% neq 0 (echo Backend CMake FAILED && pause && exit /b 1)

"%CMAKE_EXE%" --build . --config Release --parallel 8 2>&1
if %ERRORLEVEL% neq 0 (echo Backend Build FAILED && pause && exit /b 1)

REM Zkopirovat public do backend/build/public (backend ho hleda relativne)
if exist "%~dp0backend\build\public" rmdir /s /q "%~dp0backend\build\public"
xcopy /e /y /i "%~dp0backend\public\*" "%~dp0backend\build\public\" >nul
echo Public zkopirovan do backend/build/public

REM =============================================
echo.
echo [3/3] Vytvareni INSTALLERU...
REM =============================================
cd /d "%~dp0installer"
if not exist "Output" mkdir "Output"
if exist "Output\NalyzerPlus-Installer.exe" del /f /q "Output\NalyzerPlus-Installer.exe"

"%INNO_EXE%" "NalyzerQt611Setup.iss" 2>&1
if %ERRORLEVEL% neq 0 (echo Installer Build FAILED && pause && exit /b 1)

echo.
echo ========================================
echo   BUILD USPESNE DOKONCEN!
echo ========================================
echo.
echo Installer: %~dp0installer\Output\NalyzerPlus-Installer.exe
echo.
echo Spoustim installer...
start "" "%~dp0installer\Output\NalyzerPlus-Installer.exe"
echo.
pause
