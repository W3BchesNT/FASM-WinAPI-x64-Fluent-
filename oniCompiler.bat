@echo off
cls
echo ==========================================
echo       COMPILING FASM PROJECT...
echo ==========================================

:: Переходим в папку, где лежит сам батник
cd /d "%~dp0"

:: Настройки путей и имени проекта
set PROJECT_NAME=main
set FASM_DIR=%USERPROFILE%\Desktop\FASM

:: Устанавливаем переменную INCLUDE для FASM (обязательно с бэкслешем на конце)
set INCLUDE=%FASM_DIR%\INCLUDE\

:: Принудительно убиваем старые процессы
taskkill /f /im %PROJECT_NAME%.exe >nul 2>&1
taskkill /f /im app_dev_*.exe >nul 2>&1

:: Гарантированно удаляем старый бинарник
if exist %PROJECT_NAME%.exe del /f /q %PROJECT_NAME%.exe

echo Compiling %PROJECT_NAME%.asm...
echo.

:: Вызываем FASM стандартным способом без лишних флагов
"%FASM_DIR%\fasm.exe" %PROJECT_NAME%.asm %PROJECT_NAME%.exe

if %errorlevel% equ 0 (
    echo.
    echo [SUCCESS] Compiled successfully!
    echo ==========================================
    echo Running %PROJECT_NAME%.exe...
    echo ==========================================
    :: Запуск в стиле 'start' освобождает консоль, программа работает сама по себе
    start "" ".\%PROJECT_NAME%.exe"
) else (
    echo.
    echo [ERROR] Compilation failed! Check errors above.
    echo ==========================================
    pause
)
