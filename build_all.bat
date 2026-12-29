@echo off
call driver_build.bat || goto :eof
call client_build.bat || goto :eof
call loader_build.bat || goto :eof
echo.
echo done: 3rb.sys, 3rb_client.exe, 3rb.exe