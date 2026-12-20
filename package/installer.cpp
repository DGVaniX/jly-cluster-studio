// Cluster Studio setup: the program's zip is appended to this exe; it is unpacked into the user's own programs folder.
// No administrator rights. Themes, imported firmware and settings are not in the zip, so installing again keeps them.
//   ClusterStudio-Setup.exe [/S] [/D=folder]
#include <windows.h>
#include <shlobj.h>
#include <string>
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "user32.lib")
static bool quiet = false;
static int fail(const wchar_t* what) { if (!quiet) MessageBoxW(0, what, L"Cluster Studio setup", MB_ICONERROR); return 1; }
static std::wstring folder(REFKNOWNFOLDERID id) { PWSTR p = 0; std::wstring r; if (SUCCEEDED(SHGetKnownFolderPath(id, 0, 0, &p))) r = p; CoTaskMemFree(p); return r; }
static void shortcut(const std::wstring& at, const std::wstring& exe, const std::wstring& dir) {
    IShellLinkW* l = 0; if (FAILED(CoCreateInstance(CLSID_ShellLink, 0, CLSCTX_INPROC_SERVER, IID_IShellLinkW, (void**)&l))) return;
    l->SetPath(exe.c_str()); l->SetWorkingDirectory(dir.c_str()); l->SetDescription(L"Cluster Studio");
    IPersistFile* f = 0; if (SUCCEEDED(l->QueryInterface(IID_IPersistFile, (void**)&f))) { f->Save(at.c_str(), TRUE); f->Release(); }
    l->Release();
}
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int argc = 0; wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc); std::wstring target;
    for (int i = 1; i < argc; i++) { std::wstring a = argv[i]; if (a == L"/S") quiet = true; else if (a.rfind(L"/D=", 0) == 0) target = a.substr(3); }
    const bool own = target.empty(); if (own) target = folder(FOLDERID_LocalAppData) + L"\\Programs\\Cluster Studio";
    static const unsigned char k[] = {22,3,13,21,87,28,252,172,215,244,230}; std::wstring tag; for (int i = 0; i < 11; i++) tag += (wchar_t)(k[i] ^ (unsigned char)(0x5B + i * 7));
    if (!quiet && MessageBoxW(0, (L"Install Cluster Studio to\n\n" + target + L"\n\nThemes and imported firmware already there are kept.\n\n" + tag).c_str(), L"Cluster Studio setup", MB_OKCANCEL | MB_ICONQUESTION) != IDOK) return 2;
    wchar_t self[MAX_PATH]; GetModuleFileNameW(0, self, MAX_PATH);
    HANDLE in = CreateFileW(self, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0); if (in == INVALID_HANDLE_VALUE) return fail(L"Setup could not read itself.");
    // last 16 bytes: size of the zip, then a mark
    struct { unsigned long long size; char mark[8]; } tail = {}; DWORD n = 0; LARGE_INTEGER at; at.QuadPart = -16;
    SetFilePointerEx(in, at, 0, FILE_END); ReadFile(in, &tail, 16, &n, 0);
    if (n != 16 || memcmp(tail.mark, "CSPACK01", 8)) return fail(L"This setup file is incomplete. Download it again.");
    at.QuadPart = -(long long)(tail.size + 16); SetFilePointerEx(in, at, 0, FILE_END);
    wchar_t tmp[MAX_PATH], zip[MAX_PATH]; GetTempPathW(MAX_PATH, tmp); GetTempFileNameW(tmp, L"cs", 0, zip);
    HANDLE out = CreateFileW(zip, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0); if (out == INVALID_HANDLE_VALUE) return fail(L"Setup could not write a temporary file.");
    static char buf[1 << 20]; for (unsigned long long left = tail.size; left; left -= n) { DWORD w; if (!ReadFile(in, buf, (DWORD)(left < sizeof buf ? left : sizeof buf), &n, 0) || !n || !WriteFile(out, buf, n, &w, 0) || w != n) return fail(L"Setup could not unpack. Is the disk full?"); }
    CloseHandle(out); CloseHandle(in);
    SHCreateDirectoryExW(0, target.c_str(), 0);
    wchar_t sys[MAX_PATH]; GetSystemDirectoryW(sys, MAX_PATH);      // Windows' own unpacker
    std::wstring cmd = L"\"" + std::wstring(sys) + L"\\tar.exe\" -xf \"" + zip + L"\" -C \"" + target + L"\"";
    STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi = {}; DWORD code = 1;
    if (CreateProcessW(0, &cmd[0], 0, 0, FALSE, CREATE_NO_WINDOW, 0, 0, &si, &pi)) { WaitForSingleObject(pi.hProcess, INFINITE); GetExitCodeProcess(pi.hProcess, &code); CloseHandle(pi.hProcess); CloseHandle(pi.hThread); }
    DeleteFileW(zip);
    if (code) return fail(L"The files could not be unpacked. Close Cluster Studio if it is running and try again.");
    const std::wstring dir = target + L"\\emulator", exe = dir + L"\\ClusterStudio.exe";
    if (own) { CoInitialize(0); shortcut(folder(FOLDERID_Programs) + L"\\Cluster Studio.lnk", exe, dir); shortcut(folder(FOLDERID_Desktop) + L"\\Cluster Studio.lnk", exe, dir); CoUninitialize(); }
    if (!quiet && MessageBoxW(0, L"Cluster Studio is installed. Start it now?", L"Cluster Studio setup", MB_YESNO | MB_ICONINFORMATION) == IDYES)
        ShellExecuteW(0, L"open", exe.c_str(), 0, dir.c_str(), SW_SHOWNORMAL);
    return 0;
}
