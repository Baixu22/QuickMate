@echo off
setlocal enabledelayedexpansion

echo ========================================
echo Build OpenSSL 1.1.1w static libs for Win7 x64
echo ========================================

pushd "%~dp0"

set OPENSSL_SRC=%~dp0third_party\openssl-1.1.1w
set OPENSSL_OUT=%~dp0third_party\openssl-1.1.1w-msvc-static
set PERL_ZIP=%~dp0tools\strawberry-perl-5.38.4.1-64bit-portable.zip
set PERL_DIR=%~dp0tools\strawberry-perl-5.38.4.1-64bit-portable
set PERL_BIN=%PERL_DIR%\perl\bin
set LC_ALL=C
set LANG=C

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
popd
exit /b 1

:found_vcvars
echo MSVC located: !VS_VCVARS!

if not exist "%PERL_BIN%\perl.exe" (
    if exist "%PERL_ZIP%" (
        for %%A in ("%PERL_ZIP%") do if %%~zA GTR 0 (
            echo Extracting Strawberry Perl portable...
            rmdir /s /q "%PERL_DIR%" 2>nul
            mkdir "%PERL_DIR%" 2>nul
            powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "Expand-Archive -LiteralPath '%PERL_ZIP%' -DestinationPath '%PERL_DIR%' -Force"
        )
    )
)

if not exist "%PERL_BIN%\perl.exe" (
    if exist "%PERL_DIR%\perl\bin\perl.exe" set PERL_BIN=%PERL_DIR%\perl\bin
    if exist "%PERL_DIR%\strawberry-perl-5.38.4.1-64bit-portable\perl\bin\perl.exe" set PERL_BIN=%PERL_DIR%\strawberry-perl-5.38.4.1-64bit-portable\perl\bin
)

if exist "%PERL_BIN%\perl.exe" set PATH=%PERL_BIN%;%PATH%

where perl.exe >nul 2>nul
if !ERRORLEVEL! NEQ 0 (
    echo perl.exe is required to build OpenSSL from source.
    echo Put strawberry-perl-5.38.4.1-64bit-portable.zip in:
    echo %PERL_ZIP%
    echo Then rerun this script.
    echo NASM is optional because this script configures OpenSSL with no-asm.
    popd
    exit /b 1
)

if not exist "%OPENSSL_SRC%\Configure" (
    echo OpenSSL source tree not found: %OPENSSL_SRC%
    popd
    exit /b 1
)

call "!VS_VCVARS!" >nul

pushd "%OPENSSL_SRC%"

if exist makefile nmake clean >nul 2>nul

perl Configure VC-WIN64A no-shared no-asm no-tests ^
    --prefix="%OPENSSL_OUT%" ^
    --openssldir="%OPENSSL_OUT%\ssl"
if !ERRORLEVEL! NEQ 0 (
    echo OpenSSL configure failed.
    popd
    popd
    exit /b 1
)

nmake
if !ERRORLEVEL! NEQ 0 (
    echo OpenSSL build failed.
    popd
    popd
    exit /b 1
)

nmake install_sw
if !ERRORLEVEL! NEQ 0 (
    echo OpenSSL install_sw failed.
    popd
    popd
    exit /b 1
)

popd

echo.
echo OpenSSL static libraries are ready:
echo %OPENSSL_OUT%

popd