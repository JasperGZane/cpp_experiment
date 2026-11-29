@echo off
rem ============================================================
rem  Chapter 3  Classes and Objects - build script (Windows + MSVC)
rem
rem  Usage : run build_all.bat in this folder, or double-click it.
rem  Output: build\Date.exe         (Task 1 - class Date)
rem          build\Triangle.exe     (Task 2 - class Triangle)
rem          build\MyArrayDemo.exe  (Task 3 - class MyArray)
rem          build\Point.exe        (Task 4 - class Point)
rem
rem  The script locates the Visual Studio C++ toolchain through
rem  vswhere.exe, so a "Developer Command Prompt" is not required.
rem  Build commands for CMake / g++ are documented in README.md.
rem
rem  NOTE: this file is deliberately pure ASCII. cmd.exe reads a batch
rem  file using the active code page, so non-ASCII text in a UTF-8
rem  .bat file makes the parser lose the byte offset and fail.
rem ============================================================
setlocal
pushd "%~dp0"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [ERROR] vswhere.exe not found. Please install Visual Studio with the C++ workload.
    goto :fail
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
if not defined VSPATH (
    echo [ERROR] Visual Studio C++ toolset not found.
    goto :fail
)

call "%VSPATH%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul
if errorlevel 1 (
    echo [ERROR] Failed to initialize the MSVC environment.
    goto :fail
)

if not exist build mkdir build

rem /utf-8 : parse the sources as UTF-8 (Chinese comments / literals)
rem /W4    : high warning level, catches issues such as hidden members
set "CFLAGS=/nologo /EHsc /utf-8 /W4 /std:c++14"

echo [1/4] task1_Date      --^> build\Date.exe
cl %CFLAGS% /Fo:build\ /Fe:build\Date.exe task1_Date\Date.cpp
if errorlevel 1 goto :fail

echo [2/4] task2_Triangle  --^> build\Triangle.exe
cl %CFLAGS% /Fo:build\ /Fe:build\Triangle.exe task2_Triangle\Triangle.cpp
if errorlevel 1 goto :fail

echo [3/4] task3_MyArray   --^> build\MyArrayDemo.exe
cl %CFLAGS% /Fo:build\ /Fe:build\MyArrayDemo.exe task3_MyArray\main.cpp task3_MyArray\MyArray.cpp
if errorlevel 1 goto :fail

echo [4/4] task4_Point     --^> build\Point.exe
cl %CFLAGS% /Fo:build\ /Fe:build\Point.exe task4_Point\Point.cpp
if errorlevel 1 goto :fail

echo.
echo [OK] All four programs were built into the "build" folder.
popd
exit /b 0

:fail
echo.
echo [FAILED] Build aborted.
popd
exit /b 1
