# Лабораторная № 1. EnvironmentTest

Вариант 1 — информация о сборке. Программа выводит версию компилятора, значение `__cplusplus`, конфигурацию по макросу `NDEBUG` и разрядность указателя. CMake задаёт C++17 и включает `/Zc:__cplusplus` для MSVC.

## Сборка и запуск

В VS Code откройте папку `EnvironmentTest`. В палитре команд CMake Tools выберите `CMake: Configure`, затем `CMake: Build` и `CMake: Run Without Debugging`.

В Windows с генератором Visual Studio выполните из папки `EnvironmentTest` в PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\EnvironmentTest.exe
cmake --build build --config Release
.\build\Release\EnvironmentTest.exe
```

Исполняемые файлы находятся в `build/Debug/EnvironmentTest.exe` и `build/Release/EnvironmentTest.exe`. Команда `git check-ignore -v` подтвердила, что оба файла исключены правилом `build/` из корневого `.gitignore`.

## Результаты проверки

Вывод конфигурации CMake в Windows (путь к папке сборки сокращён):

```text
-- Building for: Visual Studio 18 2026
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26300.
-- The CXX compiler identification is MSVC 19.51.36260.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.51.36231/bin/Hostx64/x64/cl.exe - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (7.4s)
-- Generating done (0.1s)
-- Build files have been written to: …/EnvironmentTest/build
```

При первой сборке с настройками MSVC по умолчанию и флагом `/Zc:__cplusplus` программа показала `C++ standard: 201402` (C++14). После установки `CMAKE_CXX_STANDARD` в `17` обе конфигурации показывают `201703` (C++17).

### Debug

```text
EnvironmentTest OK
Compiler: MSVC 19.51.36260
C++ standard: 201703
Build type: Debug
Platform: 64-bit
```

### Release

```text
EnvironmentTest OK
Compiler: MSVC 19.51.36260
C++ standard: 201703
Build type: Release
Platform: 64-bit
```
