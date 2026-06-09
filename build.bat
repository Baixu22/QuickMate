@echo off
setlocal

rem Stable Win7 x64 release entry point.
rem The old MinGW/dynamic-OpenSSL build path is intentionally retired because
rem the supported target is MSVC /MT with static OpenSSL and Win7-safe imports.

call "%~dp0build_win7_release.bat"
exit /b %ERRORLEVEL%
