@echo off
set "DS_VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%DS_VSWHERE%" exit /b 1
for /f "usebackq delims=" %%I in (
`
"%DS_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
`
) do call "%%I\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCToolsInstallDir exit /b 1
exit /b 0
