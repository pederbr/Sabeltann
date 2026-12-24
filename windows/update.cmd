@echo off
rem Double-click this file to update an installed game. Your saves and settings are kept.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install.ps1" -Update
pause
