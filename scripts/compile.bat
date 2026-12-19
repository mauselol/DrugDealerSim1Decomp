@echo off
:: compile.bat - wrapper for vcvars + cl
:: Usage: compile.bat <source.cpp> <output.obj> [extra_flags...]
:: Example: compile.bat foo.cpp foo.obj /O2 /GS-
::
:: Set VCVARS_BAT to override the auto-detected vcvars path.

setlocal

set "VCVARS=%VCVARS_BAT%"

:: 1) VS2017 Build Tools (the original-era toolchain)
if not defined VCVARS if exist "C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

:: 2) VS2022+
if not defined VCVARS if exist "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not defined VCVARS if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

:: 3) Newer "VS18"-style layout (BuildTools root with vcvarsall.bat), select v141 if present
set "VCVARSALL="
if not defined VCVARS if exist "C:\Program Files\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARSALL=C:\Program Files\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
if not defined VCVARS if exist "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARSALL=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"

if "%~1"=="" goto :usage

set "SRC=%~f1"
set "OBJ=%~f2"
set "EXTRA_FLAGS=%~3 %~4 %~5 %~6 %~7 %~8 %~9"

if defined VCVARSALL goto :use_vcvarsall
if not defined VCVARS goto :vcvars_missing
if not exist "%VCVARS%" goto :vcvars_missing

call "%VCVARS%" >nul 2>&1
if errorlevel 1 goto :vcvars_failed
goto :compile

:use_vcvarsall
:: Prefer the v141 toolset when it is installed as a component
call "%VCVARSALL%" x64 -vcvars_ver=14.16 >nul 2>&1
if errorlevel 1 call "%VCVARSALL%" x64 >nul 2>&1
if errorlevel 1 goto :vcvars_failed

:compile
cl /nologo /O2 /GS- /c /Fo"%OBJ%" "%SRC%" %EXTRA_FLAGS%
exit /b %errorlevel%

:vcvars_missing
echo ERROR: no vcvars found. Install VS2017 Build Tools (v141) or set VCVARS_BAT.
exit /b 1

:vcvars_failed
echo ERROR: vcvars failed
exit /b 1

:usage
echo Usage: compile.bat ^<source.cpp^> ^<output.obj^> [extra_flags...]
exit /b 2
