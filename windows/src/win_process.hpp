#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <string>

namespace WinProcess {
  inline DWORD find_process_id(const std::wstring &exeName) {
    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
      do {
        if (_wcsicmp(pe.szExeFile, exeName.c_str()) == 0) {
          pid = pe.th32ProcessID;
          break;
        }
      } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
  }
}