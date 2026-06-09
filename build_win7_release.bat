@echo off
setlocal enabledelayedexpansion

echo ========================================
echo QuickMate Win7 x64 Release Build
echo MSVC /MT + static OpenSSL
echo ========================================

pushd "%~dp0"

set SRC_DIR=%~dp0src
set INCLUDE_DIR=%~dp0include
set BUILD_DIR=%~dp0build_msvc
set DIST_DIR=%~dp0dist_win7_x64
set OPENSSL_STATIC=%~dp0third_party\openssl-1.1.1w-msvc-static
set OUTPUT=%BUILD_DIR%\QuickMate.exe
set DIST_OUTPUT=%DIST_DIR%\QuickMate.exe

rem === Auto-detect MSVC vcvars64.bat ===
set VS_VCVARS=

rem Method 1: vswhere.exe (VS 2017+)
for /f "usebackq tokens=*" %%i in (`where vswhere.exe 2^>nul`) do (
    for /f "usebackq delims=" %%p in (`"%%i" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath 2^>nul`) do (
        if exist "%%p\VC\Auxiliary\Build\vcvars64.bat" (
            set "VS_VCVARS=%%p\VC\Auxiliary\Build\vcvars64.bat"
            goto :found_vcvars
        )
    )
)

rem Method 2: Common install paths
for %%d in (
    "D:\dev_c++"
    "C:\Program Files\Microsoft Visual Studio\2022\Community"
    "C:\Program Files\Microsoft Visual Studio\2022\Professional"
    "C:\Program Files\Microsoft Visual Studio\2022\Enterprise"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional"
    "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise"
    "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community"
    "C:\Program Files (x86)\Microsoft Visual Studio\2017\Professional"
    "C:\Program Files (x86)\Microsoft Visual Studio\2017\Enterprise"
    "C:\BuildTools"
) do (
    if exist "%%~d\VC\Auxiliary\Build\vcvars64.bat" (
        set "VS_VCVARS=%%~d\VC\Auxiliary\Build\vcvars64.bat"
        goto :found_vcvars
    )
)

rem Method 3: Environment variable
if defined VCINSTALLDIR (
    if exist "%VCINSTALLDIR%Auxiliary\Build\vcvars64.bat" (
        set "VS_VCVARS=%VCINSTALLDIR%Auxiliary\Build\vcvars64.bat"
        goto :found_vcvars
    )
)

echo [ERROR] Cannot find MSVC vcvars64.bat
echo Please install Visual Studio with "MSVC C++ x64/x86 build tools"
echo Or set VS_VCVARS environment variable to the full path of vcvars64.bat
popd
exit /b 1

:found_vcvars
echo MSVC located: !VS_VCVARS!

if not exist "%OPENSSL_STATIC%\include\openssl\ssl.h" (
    echo Static OpenSSL headers not found.
    echo Run build_openssl_static_msvc.bat first.
    popd
    exit /b 1
)

if not exist "%OPENSSL_STATIC%\lib\libssl.lib" (
    echo Static OpenSSL libssl.lib not found.
    echo Run build_openssl_static_msvc.bat first.
    popd
    exit /b 1
)

if not exist "%OPENSSL_STATIC%\lib\libcrypto.lib" (
    echo Static OpenSSL libcrypto.lib not found.
    echo Run build_openssl_static_msvc.bat first.
    popd
    exit /b 1
)

call "!VS_VCVARS!" >nul

mkdir "%BUILD_DIR%" 2>nul
mkdir "%DIST_DIR%" 2>nul
del /Q "%BUILD_DIR%\*.obj" "%BUILD_DIR%\*.res" "%OUTPUT%" 2>nul
del /Q "%DIST_DIR%\*" 2>nul

set RES_FILE=
if exist "%~dp0app.rc" (
    rc.exe /nologo /fo "%BUILD_DIR%\app.res" "%~dp0app.rc"
    if !ERRORLEVEL! EQU 0 set RES_FILE="%BUILD_DIR%\app.res"
)

cl.exe /nologo /std:c++17 /O1 /GL /Gy /Gw /GF /MT /EHsc /W3 /utf-8 ^
    /D_WIN32_WINNT=0x0601 /DWINVER=0x0601 /DUNICODE /D_UNICODE /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS ^
    /Fo"%BUILD_DIR%\\" ^
    /I"%INCLUDE_DIR%" ^
    /I"%OPENSSL_STATIC%\include" ^
    "%SRC_DIR%\main.cpp" ^
    "%SRC_DIR%\OpenSSLHttpClient.cpp" ^
    "%SRC_DIR%\Win7Compat.cpp" ^
    !RES_FILE! ^
    /Fe"%OUTPUT%" ^
    /link /SUBSYSTEM:WINDOWS /LTCG /OPT:REF /OPT:ICF /INCREMENTAL:NO ^
    "%OPENSSL_STATIC%\lib\libssl.lib" ^
    "%OPENSSL_STATIC%\lib\libcrypto.lib" ^
    user32.lib gdi32.lib shell32.lib comctl32.lib ole32.lib gdiplus.lib ^
    d3d11.lib dxgi.lib shlwapi.lib imm32.lib msimg32.lib comdlg32.lib uxtheme.lib ^
    ws2_32.lib advapi32.lib crypt32.lib

if !ERRORLEVEL! NEQ 0 (
    echo.
    echo Release build failed.
    popd
    exit /b 1
)

copy /Y "%OUTPUT%" "%DIST_OUTPUT%" >nul

echo.
echo Release build successful.
echo Dist: %DIST_OUTPUT%

popd