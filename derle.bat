@echo off
rem Saat24.exe dosyasini bu klasordeki kaynaktan uretir. Visual Studio C++ araclari gerekir.
setlocal
set "VS="
pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer" || goto yok
for /f "delims=" %%i in ('vswhere.exe -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "VS=%%i"
popd
if not defined VS goto yok
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0"
rem Calisan saat dosyayi kilitler: once duzgunce kapat
taskkill /im Saat24.exe >nul 2>nul && timeout /t 2 /nobreak >nul
rc /nologo saat.rc || goto hata
cl /nologo /utf-8 /std:c++17 /O2 /MT /EHsc Saat24.cpp saat.res /Fe:Saat24.exe || goto hata
del Saat24.obj saat.res 2>nul
echo.
echo Hazir: %~dp0Saat24.exe
start "" "%~dp0Saat24.exe"
pause
exit /b 0
:yok
echo Visual Studio C++ araclari bulunamadi. Visual Studio Installer'dan "Desktop development with C++" ekleyin.
pause
exit /b 1
:hata
echo.
echo Derleme basarisiz. Yukaridaki hata satirlarini Claude'a gonderin.
pause
exit /b 1
