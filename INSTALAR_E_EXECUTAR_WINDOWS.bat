@echo off
setlocal
cd /d "%~dp0"
if exist miniaudio.h goto compilar
curl.exe --fail --location --retry 2 -o miniaudio.h.tmp https://raw.githubusercontent.com/mackron/miniaudio/0.11.21/miniaudio.h
if errorlevel 1 goto falha
findstr /c:"miniaudio - v0.11.21" miniaudio.h.tmp >nul
if errorlevel 1 goto falha
for %%I in (miniaudio.h.tmp) do if %%~zI LSS 1000000 goto falha
move /y miniaudio.h.tmp miniaudio.h >nul
:compilar
gcc -O2 -std=c11 mine.c semana11_fx.c -o mine.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lwinmm -lole32 -luuid -lws2_32 -ladvapi32 -lm
if errorlevel 1 exit /b 1
mine.exe
exit /b %errorlevel%
:falha
if exist miniaudio.h.tmp del miniaudio.h.tmp
echo Falha ao obter miniaudio.h v0.11.21. Verifique a conexao.
exit /b 1
