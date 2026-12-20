// "Cluster Studio.exe" at the top of the download: starts the program in the emulator folder beside it.
#include <windows.h>
#include <string>
#pragma comment(lib, "user32.lib")
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR args, int show) {
    wchar_t self[MAX_PATH]; GetModuleFileNameW(0, self, MAX_PATH);
    std::wstring dir(self); dir.erase(dir.find_last_of(L'\\')); dir += L"\\emulator";
    std::wstring cmd = L"\"" + dir + L"\\ClusterStudio.exe\""; if (*args) cmd += std::wstring(L" ") + args;
    STARTUPINFOW si = { sizeof si }; si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = (WORD)show; PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(0, &cmd[0], 0, 0, FALSE, 0, 0, dir.c_str(), &si, &pi)) {
        MessageBoxW(0, L"The emulator folder is missing. Unzip the whole download, then start Cluster Studio again.", L"Cluster Studio", MB_ICONERROR); return 1; }
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread); return 0;
}
