@echo off
rem ============================================================
rem  Chapter 3  Classes and Objects - run all four programs
rem  with the sample inputs given by the task description.
rem
rem  Run build_all.bat first. The expected screen output of each
rem  task is stored in the "results" folder as reference.
rem
rem  NOTE: pure ASCII on purpose (see build_all.bat for details).
rem ============================================================
setlocal
pushd "%~dp0"

if not exist build\Date.exe (
    echo [ERROR] build\Date.exe not found. Run build_all.bat first.
    goto :end
)

echo ============================================================
echo  Task 1 - class Date      sample 1 : 2026 11 24
echo ============================================================
build\Date.exe < task1_Date\input1.txt

echo.
echo ============================================================
echo  Task 1 - class Date      sample 2 : 2026 1 1
echo ============================================================
build\Date.exe < task1_Date\input2.txt

echo.
echo ============================================================
echo  Task 2 - class Triangle  sample 1 : 3 4 5
echo ============================================================
build\Triangle.exe < task2_Triangle\input1.txt

echo.
echo ============================================================
echo  Task 2 - class Triangle  sample 2 : 1 2 5
echo ============================================================
build\Triangle.exe < task2_Triangle\input2.txt

echo.
echo ============================================================
echo  Task 3 - class MyArray
echo ============================================================
build\MyArrayDemo.exe

echo.
echo ============================================================
echo  Task 4 - class Point     sample : A(0 0 0)  B(3 4 12)
echo ============================================================
build\Point.exe < task4_Point\input1.txt

:end
echo.
popd
endlocal
