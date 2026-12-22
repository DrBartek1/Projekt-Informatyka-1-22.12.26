@echo off
setlocal
cd /d "%~dp0"

set "MINGW_BIN=C:\SFML\mingw64\bin"
set "SFML_DIR=C:\SFML\SFML-3.0.0"

set "GPP=%MINGW_BIN%\g++.exe"
set "SFML_INC=%SFML_DIR%\include"
set "SFML_LIB=%SFML_DIR%\lib"
set "SFML_BIN=%SFML_DIR%\bin"
set "PATH=%SFML_BIN%;%MINGW_BIN%;%PATH%"

if not exist "%GPP%" (
    echo Nie znaleziono kompilatora: "%GPP%"
    goto end
)
if not exist "%SFML_INC%\SFML\Graphics.hpp" (
    echo Nie znaleziono SFML: "%SFML_INC%\SFML\Graphics.hpp"
    goto end
)

"%GPP%" -std=c++17 -Wall -Wextra -c tests.cpp Stone.cpp GameState.cpp -I"%SFML_INC%"
if errorlevel 1 goto error

"%GPP%" tests.o Stone.o GameState.o -o tests.exe -L"%SFML_LIB%" -lsfml-graphics -lsfml-window -lsfml-system
if errorlevel 1 goto error

tests.exe
goto end

:error
echo Blad kompilacji testow!

:end
pause
