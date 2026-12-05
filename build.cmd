@echo off
if not defined VCToolsInstallDir call "%~dp0find-vcvars.cmd"
if errorlevel 1 exit /b 1
if not exist "%~dp0build" mkdir "%~dp0build"
cd /d "%~dp0build"
cl /nologo /MT /O2 /Gy /EHsc /std:c++20 /utf-8 /wd4828 /DNOMINMAX /DDS5W_BUILD_LIB /D_CRT_SECURE_NO_WARNINGS /I"%~dp0third_party\dualsensitive\src\core" /I"%~dp0third_party\dualsensitive\src\core\udp" /I"%~dp0third_party\dualsensitive\include" /I"%~dp0src" /I"%~dp0third_party\minhook\include" /c "%~dp0third_party\dualsensitive\src\core\logger.cpp" /FoHidLogger.obj
if errorlevel 1 exit /b 1
cl /nologo /MT /O2 /Gy /EHsc /std:c++20 /utf-8 /wd4828 /DNOMINMAX /DDS5W_BUILD_LIB /D_CRT_SECURE_NO_WARNINGS /I"%~dp0third_party\dualsensitive\src\core" /I"%~dp0third_party\dualsensitive\src\core\udp" /I"%~dp0third_party\dualsensitive\include" /I"%~dp0src" /I"%~dp0third_party\minhook\include" /LD "%~dp0third_party\dualsensitive\src\core\DS_CRC32.cpp" "%~dp0third_party\dualsensitive\src\core\DS5_Input.cpp" "%~dp0third_party\dualsensitive\src\core\DS5_Output.cpp" "%~dp0third_party\dualsensitive\src\core\Helpers.cpp" "%~dp0third_party\dualsensitive\src\core\IO.cpp" "%~dp0third_party\dualsensitive\src\core\udp\udp.cpp" "%~dp0third_party\dualsensitive\src\dualsensitive.cpp" "%~dp0src\dllmain.cpp" "%~dp0src\Logger.cpp" "%~dp0src\Utils.cpp" "%~dp0src\Config.cpp" "%~dp0src\DualsenseMod.cpp" "%~dp0src\rva\sscan\Pattern.cpp" "%~dp0third_party\minhook\src\buffer.c" "%~dp0third_party\minhook\src\hook.c" "%~dp0third_party\minhook\src\trampoline.c" "%~dp0third_party\minhook\src\hde\hde32.c" "%~dp0third_party\minhook\src\hde\hde64.c" HidLogger.obj /link /OUT:dualsense-native.dll /OPT:REF setupapi.lib hid.lib cfgmgr32.lib ws2_32.lib user32.lib shell32.lib ole32.lib
if errorlevel 1 exit /b 2
cl /nologo /MT /O2 /Gy /EHsc /std:c++20 /utf-8 /wd4828 /DNOMINMAX /DDS5W_BUILD_LIB /D_CRT_SECURE_NO_WARNINGS /I"%~dp0third_party\dualsensitive\src\core" /I"%~dp0third_party\dualsensitive\src\core\udp" /I"%~dp0third_party\dualsensitive\include" /I"%~dp0src" /I"%~dp0third_party\minhook\include" "%~dp0tests\trigger-report-test.cpp" Logger.obj Config.obj Utils.obj Pattern.obj buffer.obj hook.obj trampoline.obj hde32.obj hde64.obj DS5_Output.obj dualsensitive.obj IO.obj DS5_Input.obj DS_CRC32.obj Helpers.obj HidLogger.obj udp.obj /link /OUT:trigger-report-test.exe setupapi.lib hid.lib cfgmgr32.lib ws2_32.lib user32.lib shell32.lib ole32.lib
if errorlevel 1 exit /b 3
trigger-report-test.exe
if errorlevel 1 exit /b 4
echo Original v1.0.1 weapon-state, trigger packets, and transition tests passed.
