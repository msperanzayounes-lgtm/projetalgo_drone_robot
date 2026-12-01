@echo off
rem ============================================================
rem  EcoBots - compile le programme et les tests (MinGW : gcc)
rem  Utilisation : double-clic, ou "compiler.bat" depuis la racine
rem  du depot. Les .exe crees sont ignores par Git (.gitignore).
rem  "compiler.bat sanspause" : n'attend pas de touche a la fin.
rem ============================================================
cd /d "%~dp0"

where gcc >nul 2>nul
if errorlevel 1 (
    echo gcc est introuvable : installez MinGW ou ouvrez un terminal ou gcc est dans le PATH.
    goto erreur
)

echo [1/3] Programme : ecobots.exe
gcc -Wall -Wextra -o ecobots.exe src\main.c src\simulation.c src\affichage.c -Isrc
if errorlevel 1 goto erreur

echo [2/3] Tests de la partie 1 : test_partie1.exe
gcc -Wall -Wextra -o test_partie1.exe tests\test_partie1.c src\simulation.c -Isrc
if errorlevel 1 goto erreur

echo [3/3] Tests de la partie 2 : test_partie2.exe
gcc -Wall -Wextra -o test_partie2.exe tests\test_partie2.c src\simulation.c -Isrc
if errorlevel 1 goto erreur

echo.
echo Tout est compile sans erreur.
echo   Jouer            : ecobots.exe
echo   Lancer les tests : test_partie1.exe puis test_partie2.exe
if not "%1"=="sanspause" pause
exit /b 0

:erreur
echo.
echo *** ERREUR : lisez les messages ci-dessus, corrigez, puis relancez. ***
if not "%1"=="sanspause" pause
exit /b 1
