@echo off
rc /nologo resource.rc || exit /b 1
cl /nologo /MT /O2 /EHsc /std:c++17 /DUNICODE /D_UNICODE main.cpp launch.cpp resource.res ^
   /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib advapi32.lib shell32.lib shlwapi.lib /OUT:3rb.exe || exit /b 1
echo built 3rb.exe