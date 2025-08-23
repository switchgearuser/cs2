#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <string>

namespace WinMemory {
  inline HANDLE open(DWORD pid) {
    return OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION | PROCESS_QUERY_INFORMATION, FALSE, pid);
  }

  template <typename T>
  inline bool read(HANDLE h, uintptr_t addr, T &out) {
    SIZE_T readSz = 0;
    return ReadProcessMemory(h, reinterpret_cast<LPCVOID>(addr), &out, sizeof(T), &readSz) && readSz == sizeof(T);
  }

  template <typename T>
  inline bool write(HANDLE h, uintptr_t addr, const T &val) {
    SIZE_T wrSz = 0;
    return WriteProcessMemory(h, reinterpret_cast<LPVOID>(addr), &val, sizeof(T), &wrSz) && wrSz == sizeof(T);
  }

  inline uintptr_t module_base(DWORD pid, const std::wstring &moduleName) {
    uintptr_t result = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    MODULEENTRY32W me{}; me.dwSize = sizeof(me);
    if (Module32FirstW(snap, &me)) {
      do {
        if (_wcsicmp(me.szModule, moduleName.c_str()) == 0) { result = reinterpret_cast<uintptr_t>(me.modBaseAddr); break; }
      } while (Module32NextW(snap, &me));
    }
    CloseHandle(snap);
    return result;
  }
}