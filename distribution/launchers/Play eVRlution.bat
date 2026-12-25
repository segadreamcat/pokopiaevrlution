@echo off
setlocal
cd /d "%~dp0"
if not exist "%~dp0pkp.exe" (
  echo Run Setup.exe first. Launch this file from your game folder.
  pause
  exit /b 1
)
set "NXRT_PLAY_CONTROLS=%~dp0evr-performance.ini"
set "NXRT_VR_ENABLED=1"
set "NXRT_INPUT_JC2_MOUSE=off"
set "NXRT_VR_PANEL_WIDTH=9"
set "NXRT_VR_PANEL_DISTANCE=5"
set "NXRT_PKP_VR_HALF_RATE_PACING=0"
set "NXRT_PKP_VR_FRAME_GENERATION=1"
start "Play eVRlution" /D "%~dp0" "%~dp0pkp.exe" --log "%~dp0evr-framegen.log"
