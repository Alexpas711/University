@echo off
chcp 65001 >nul
title Гоночный инженер
cd /d "%~dp0"

echo.
echo  ═══════════════════════════════════════
echo   Гоночный инженер — запуск сервера
echo  ═══════════════════════════════════════
echo.

where py >nul 2>&1
if %errorlevel%==0 (
    set PY=py
) else (
    where python >nul 2>&1
    if %errorlevel%==0 (
        set PY=python
    ) else (
        echo [ОШИБКА] Python не найден.
        echo Установите с https://www.python.org/downloads/
        echo При установке отметьте "Add python.exe to PATH"
        pause
        exit /b 1
    )
)

echo [1/3] Проверка зависимостей...
%PY% -m pip install -r requirements.txt -q

echo [2/3] Запуск сервера...
echo.
echo  Откройте в браузере:  http://localhost:3000
echo  Для остановки нажмите Ctrl+C
echo.

start "" "http://localhost:3000"

echo [3/3] Сервер работает...
%PY% server.py

pause
