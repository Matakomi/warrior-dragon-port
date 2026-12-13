@echo off
rem Builds build\wdragon.exe with MSVC (x86). "build.bat test" adds test hooks,
rem "build.bat cheats" the cheats menu.
setlocal
cd /d "%~dp0"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (echo Visual C++ Build Tools not found & exit /b 1)
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul || exit /b 1

rem /GF-: the 2000 code writes into string literals (see GE2D_Menu).
set HOOKS=
if "%1"=="test" set HOOKS=/DWD_TESTHOOKS /Zi /Oy- /Fdbuild\obj\ 

set OUT=build
if not "%1"=="cheats" set HOOKS=%HOOKS% /DWD_RELEASE

if not exist %OUT%\obj mkdir %OUT%\obj
set CFLAGS=/nologo /MP /O2 /GF- /W1 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS %HOOKS% /Fo%OUT%\obj\
rem The program icon.
rc /nologo /fo%OUT%\obj\app.res platform\app.rc || exit /b 1
rem The music player keeps signed char; the game needs /J for accented text.
cl %CFLAGS% /c src\DPLAYC\DPLAYC.C src\EDSH\EDSH.C third_party\stb_vorbis.c || exit /b 1
cl %CFLAGS% /J /Fe%OUT%\wdragon.exe ^
   platform\lowos_win32.c platform\memserve.c platform\dataserv.c platform\text.c platform\mods.c platform\video_d3d.c platform\hd2d.c platform\settings.c ^
   platform\i18n.c src\GE2D\GE2D.C src\WD\WD.C src\JUKEBOX\JUKEBOX.C ^
   %OUT%\obj\DPLAYC.obj %OUT%\obj\EDSH.obj %OUT%\obj\stb_vorbis.obj %OUT%\obj\app.res ^
   /link /subsystem:windows user32.lib gdi32.lib winmm.lib dbghelp.lib d3d11.lib d3dcompiler.lib dxguid.lib ole32.lib windowscodecs.lib mfplat.lib mfreadwrite.lib mfuuid.lib uuid.lib || exit /b 1
cl %CFLAGS% /utf-8 /Fe%OUT%\launcher.exe platform\launcher.c platform\options.c %OUT%\obj\mods.obj %OUT%\obj\stb_vorbis.obj %OUT%\obj\video_d3d.obj %OUT%\obj\hd2d.obj %OUT%\obj\settings.obj %OUT%\obj\app.res ^
   /link /subsystem:windows /manifest:embed d3d11.lib d3dcompiler.lib dxguid.lib user32.lib gdi32.lib comctl32.lib shell32.lib ole32.lib windowscodecs.lib mfplat.lib mfreadwrite.lib mfuuid.lib uuid.lib || exit /b 1
if not exist %OUT%\lang mkdir %OUT%\lang
copy /y lang\*.txt %OUT%\lang >nul
if not exist %OUT%\fonts mkdir %OUT%\fonts
copy /y fonts\*.* %OUT%\fonts >nul
if not exist %OUT%\art mkdir %OUT%\art
copy /y art\*.png %OUT%\art >nul
if exist data\wdragon.dat copy /y data\wdragon.dat %OUT% >nul
if not exist %OUT%\wdragon.dat echo Note: put the original wdragon.dat in data\ and build again.
exit /b %errorlevel%
