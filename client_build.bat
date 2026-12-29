@echo off
setlocal
if not exist third_party\imgui (
  git clone --depth 1 --branch v1.90.9 https://github.com/ocornut/imgui third_party\imgui || exit /b 1
)
cl /nologo /MT /O2 /EHsc /std:c++17 /DUNICODE /D_UNICODE /I third_party\imgui /I third_party\imgui\backends ^
   client_main.cpp mem.cpp sdk.cpp config.cpp overlay.cpp menu.cpp markers.cpp assist.cpp angles.cpp ^
   third_party\imgui\imgui.cpp third_party\imgui\imgui_draw.cpp third_party\imgui\imgui_tables.cpp ^
   third_party\imgui\imgui_widgets.cpp ^
   third_party\imgui\backends\imgui_impl_dx11.cpp third_party\imgui\backends\imgui_impl_win32.cpp ^
   /link /SUBSYSTEM:WINDOWS d3d11.lib dxgi.lib dwmapi.lib user32.lib gdi32.lib /OUT:3rb_client.exe || exit /b 1
echo built 3rb_client.exe