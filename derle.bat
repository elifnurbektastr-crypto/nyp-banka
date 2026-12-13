@echo off
rem Visual Studio 2022 C++ derleyicisiyle (cl.exe) komut satirindan derler.
rem Visual Studio arayuzunden calismak icin: Dosya > Ac > Klasor ile bu klasoru acin
rem (CMakeLists.txt otomatik taninir) ya da README'deki adimlari izleyin.
setlocal
set VCVARS="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if not exist %VCVARS% (
    echo Visual Studio 2022 C++ araclari bulunamadi.
    exit /b 1
)
call %VCVARS% >nul
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /EHsc /W4 /utf-8 /Iinclude src\*.cpp /Fobuild\ /Febuild\banka.exe
if errorlevel 1 exit /b 1
echo.
echo Derleme tamam: build\banka.exe
