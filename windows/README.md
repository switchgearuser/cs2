# CS2 Windows Overlay (Skeleton)

Этот проект — минимальный оверлей для Windows (Win32 + GDI): рисует перекрестие и круг FOV поверх экрана. Память/сигнатуры и логика аимбота — заглушки, их нужно дополнять под Windows (client.dll/engine2.dll и т. п.).

## Требования
- Windows 10/11 x64
- Visual Studio 2022 (либо MSVC Build Tools)
- CMake 3.20+

## Сборка
```powershell
# Откройте "x64 Native Tools Command Prompt for VS 2022"
cd windows
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Запуск
```powershell
cd windows/build/Release
# Запуск от имени администратора рекомендуется
./cs2_win_overlay.exe
```

Горячие клавиши по умолчанию:
- END: выход
- F8: включить/выключить перекрестие
- F9: включить/выключить круг FOV

## Что дальше
- Добавить чтение памяти: OpenProcess/ReadProcessMemory/WriteProcessMemory
- Поиск модулей client.dll/engine2.dll через Toolhelp32
- Реализовать преобразование WorldToScreen и ESP как в Linux-версии
- Реализовать сглаживание/таргетинг для аимбота