#include "DualsenseMod.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cwchar>

namespace {
DWORD WINAPI StartMod(void*) {
    wchar_t exe[32768]{};
    const DWORD length = GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
    if (!length || length >= ARRAYSIZE(exe)) return 0;
    const auto slash = std::wcsrchr(exe, L'\\');
    if (_wcsicmp(slash ? slash + 1 : exe, L"Dead Space.exe") != 0) return 0;
    HMODULE self{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&StartMod), &self)) return 0;
    DualsenseMod::Init();
    return 0;
}
}

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        if (HANDLE worker = CreateThread(nullptr, 0, StartMod, nullptr, 0, nullptr)) CloseHandle(worker);
    }
    return TRUE;
}
