@echo off
sc delete LabPipeService 2>nul
sc create LabPipeService binPath= "C:\lab\PipeService.exe" obj= "LocalSystem" start= demand
ConfigTool.exe "\\.\pipe\AttackPipe"
PipeExploit.exe
sc start LabPipeService
