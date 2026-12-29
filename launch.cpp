#include <windows.h>
#include <string>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

static std::wstring Dir() {
    wchar_t p[MAX_PATH]; GetModuleFileNameW(nullptr, p, MAX_PATH);
    PathRemoveFileSpecW(p);
    return std::wstring(p) + L"\\";
}

bool MapDriver() {
    std::wstring km = Dir() + L"kdmapper.exe";
    std::wstring sys = Dir() + L"3rb.sys";
    if (GetFileAttributesW(km.c_str()) == INVALID_FILE_ATTRIBUTES) return false;
    if (GetFileAttributesW(sys.c_str()) == INVALID_FILE_ATTRIBUTES) return false;
    std::wstring cmd = L"\"" + km + L"\" \"" + sys + L"\"";
    STARTUPINFOW si{ sizeof(si) };
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
        return false;
    WaitForSingleObject(pi.hProcess, 20000);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    return code == 0;
}

bool StartClient() {
    std::wstring exe = Dir() + L"3rb_client.exe";
    return (INT_PTR)ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, nullptr, SW_SHOW) > 32;
}