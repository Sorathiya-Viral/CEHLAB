@echo off
echo ========================================
echo Named Pipe Impersonation Lab Deployment
echo ========================================
echo.

REM Create standard deployment path
set LABDIR=C:\Program Files\myApp
mkdir "%LABDIR%" 2>nul

REM Add Registry key for service configuration
echo Creating registry key for service configuration...
reg add "HKLM\SOFTWARE\LabPipeService" /v LogPath /t REG_SZ /d "C:\log.txt" /f
echo Created registry key for service configuration.
echo.

REM Install service (requires Admin once)
echo Installing service...
sc delete LabPipeService 2>nul
sc create LabPipeService binPath= "%LABDIR%\PipeService.exe" obj= "LocalSystem" type= own start= demand
sc description LabPipeService "Named Pipe Lab Vulnerable Service"
sc start LabPipeService
echo.

echo ========================================
echo SUCCESS! Lab deployed to: %LABDIR%
echo ========================================
echo Next steps:
echo 1. Login as Sheila / test
echo 2. cd "C:\Program Files\myApp"
echo 3. Follow README.md Step-by-Step Attack
echo.
echo To uninstall: sc delete LabPipeService and rmdir /s /q "%LABDIR%"
pause
