@echo off
:: compile.bat - wrapper for vcvars64 + cl
:: Usage: compile.bat <source.cpp> <output.obj> [extra_flags...]
:: Example: compile.bat foo.cpp foo.obj /O2 /GS-

setlocal

:: ---- CONFIGURE THESE PATHS FOR YOUR MACHINE ----
set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
:: ------------------------------------------------

if "%~1"=="" goto :usage

set "SRC=%~f1"
set "OBJ=%~f2"
set "EXTRA_FLAGS=%~3 %~4 %~5 %~6 %~7 %~8 %~9"

if not exist "%VCVARS%" goto :vcvars_missing

call "%VCVARS%" >nul 2>&1
if errorlevel 1 goto :vcvars_failed

cl /nologo /O2 /GS- /c /Fo"%OBJ%" "%SRC%" %EXTRA_FLAGS%
exit /b %errorlevel%

:vcvars_missing
echo ERROR: vcvars64.bat not found at %VCVARS%
echo Edit compile.bat and set VCVARS to the correct path.
exit /b 1

:vcvars_failed
echo ERROR: vcvars64 failed
exit /b 1

:usage
echo Usage: compile.bat ^<source.cpp^> ^<output.obj^> [extra_flags...]
exit /b 2