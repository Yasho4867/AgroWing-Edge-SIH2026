@echo off
setlocal
cd /d "%~dp0"
set "OPEN_URL=http://localhost:8000/simulation/master_system_command_center.html"

echo =================================================================
echo  SIH 2026 Autonomous Edge Command Center
echo  Serving from: %CD%
echo =================================================================

REM Check if Ollama service is active
curl.exe -s http://127.0.0.1:11434/api/tags >nul 2>nul
if errorlevel 1 (
    echo Starting local Ollama GPU AI runtime...
    start "Ollama AI Server" /min ollama serve
    timeout /t 2 >nul
) else (
    echo Local Ollama GPU AI runtime is active on port 11434.
)

echo Opening Command Center: %OPEN_URL%
start "SIH Command Center" "%OPEN_URL%"

where py >nul 2>nul
if not errorlevel 1 (
    REM Check if port 8000 is already active
    curl.exe -s http://localhost:8000 >nul 2>nul
    if not errorlevel 1 (
        echo Web server is already active on http://localhost:8000.
        echo System ready for live presentation!
        pause
    ) else (
        echo Starting web server on port 8000...
        py -m http.server 8000
    )
) else (
    echo.
    echo Python is required to host the dashboard. Install Python 3.11+, then run this file again.
    pause
)
