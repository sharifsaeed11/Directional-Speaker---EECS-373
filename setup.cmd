@echo off
rem One-step setup for Windows. Double-click this file.
rem Finds ModusToolbox, then runs setup.sh inside its modus-shell.
setlocal
set "TOOLS="

rem Later matches win, so a CY_TOOLS_PATHS setting overrides the standard folders.
for /d %%D in ("%USERPROFILE%\ModusToolbox\tools_*") do if exist "%%~D\modus-shell\bin\bash.exe" set "TOOLS=%%~D"
for /d %%D in ("%USERPROFILE%\Infineon\Tools\ModusToolbox\tools_*") do if exist "%%~D\modus-shell\bin\bash.exe" set "TOOLS=%%~D"
for /d %%D in ("C:\Infineon\Tools\ModusToolbox\tools_*") do if exist "%%~D\modus-shell\bin\bash.exe" set "TOOLS=%%~D"
if defined CY_TOOLS_PATHS if exist "%CY_TOOLS_PATHS%\modus-shell\bin\bash.exe" set "TOOLS=%CY_TOOLS_PATHS%"

if not defined TOOLS goto :notools

rem make needs forward slashes. Use the same tools folder for make and the shell.
set "CY_TOOLS_PATHS=%TOOLS:\=/%"
set "SCRIPT=%~dp0setup.sh"
set "SCRIPT=%SCRIPT:\=/%"

echo Using ModusToolbox tools in %CY_TOOLS_PATHS%
"%TOOLS%\modus-shell\bin\bash.exe" --login "%SCRIPT%"
if errorlevel 1 goto :failed

echo.
echo Setup finished.
where code >nul 2>nul
if errorlevel 1 goto :nocode
set "WS="
for %%F in ("%~dp0speaker\*.code-workspace") do set "WS=%%~F"
if not defined WS goto :nows
echo Opening VS Code...
call code "%WS%"
goto :done

:nows
echo No .code-workspace file was generated. Open the speaker folder in VS Code.
goto :done

:nocode
echo Open the .code-workspace file in the speaker folder in VS Code.
goto :done

:notools
echo ERROR: ModusToolbox was not found.
echo Install ModusToolbox 3.8 or newer. If it is already installed somewhere
echo unusual, set the CY_TOOLS_PATHS environment variable to its tools_X.Y folder.
pause
exit /b 1

:failed
echo.
echo Setup did NOT finish. Read the error above.
pause
exit /b 1

:done
pause
exit /b 0
