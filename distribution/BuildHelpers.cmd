@echo off
setlocal
cd /d "%~dp0"
if not exist bin mkdir bin
cl /nologo /O2 /DNDEBUG /MT /std:c++20 /EHsc /Fo:bin\ /DMINIZ_NO_ARCHIVE_APIS /DMINIZ_NO_TIME /DMINIZ_NO_ZLIB_COMPATIBLE_NAMES /D_CRT_SECURE_NO_WARNINGS Pictures.cpp bc7decomp_ref.cpp miniz.c /Fe:bin\Pictures.exe
if errorlevel 1 exit /b 1
if exist Setup.cs "%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /optimize+ /platform:x64 /out:bin\Setup.exe /r:System.Windows.Forms.dll Setup.cs
exit /b %errorlevel%
