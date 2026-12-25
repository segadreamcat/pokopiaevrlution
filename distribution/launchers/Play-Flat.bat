@echo off
setlocal
cd /d "%~dp0"
if not exist "%~dp0pkp.exe" (
  echo Run Setup.exe first. Launch this file from your game folder.
  pause
  exit /b 1
)
set "NXRT_PLAY_CONTROLS=%~dp0controls.ini"
set "NXRT_VR_ENABLED=0"
start "eVRlution Flat" /D "%~dp0" "%~dp0pkp.exe" --log "%~dp0evr-flat.log"
