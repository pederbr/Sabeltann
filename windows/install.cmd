@echo off
rem Double-click this file. It asks for administrator rights, because the game installs to Program Files.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" %*
pause
