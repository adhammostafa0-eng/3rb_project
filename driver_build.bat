@echo off
cl /nologo /kernel /GS- /O2 /c /D_AMD64_ /DAMD64 driver.cpp || exit /b 1
link /nologo /DRIVER /SUBSYSTEM:NATIVE /ENTRY:DriverEntry /OUT:3rb.sys driver.obj || exit /b 1
echo built 3rb.sys