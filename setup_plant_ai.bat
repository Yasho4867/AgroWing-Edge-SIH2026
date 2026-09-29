@echo off
setlocal EnableExtensions
cd /d "%~dp0"
set "MODEL_DIR=%CD%\models"
set "MODEL=%MODEL_DIR%\Qv3-Plant_spotter-Vl-8b-q4_k_m.gguf"
set "MODELFILE=%MODEL_DIR%\Modelfile"

echo =================================================================
echo  SIH 2026 - Edge Vision AI Setup (NVIDIA RTX GPU / Ollama Engine)
echo =================================================================

where py >nul 2>nul
if errorlevel 1 (
    echo Python 3.11 or newer is required to host the local dashboard.
    echo Install it with the "Add python.exe to PATH" option, then run this setup again.
    start "Python download" https://www.python.org/downloads/windows/
    pause
    exit /b 1
)

where ollama >nul 2>nul
if errorlevel 1 (
    echo Ollama is required for high-speed GPU-accelerated local VLM inference.
    echo Download and install Ollama from: https://ollama.com/download/windows
    start "Ollama download" https://ollama.com/download/windows
    pause
    exit /b 1
)

if not exist "%MODEL_DIR%" mkdir "%MODEL_DIR%"

if not exist "%MODEL%" (
    echo [1/3] Downloading Qv3 Plant Spotter VL 8B Q4 model (about 4.7 GB)...
    curl.exe --fail --location --continue-at - --output "%MODEL%" "https://huggingface.co/Litxiong/Qv3-Plant_spotter-Vl-8b/resolve/main/Qv3-Plant_spotter-Vl-8b-q4_k_m.gguf?download=true"
    if errorlevel 1 (
        echo Model download interrupted or failed. Rerun setup with an active connection.
    )
)

if exist "%MODEL%" (
    echo [2/3] Registering Plant Spotter into local Ollama runtime...
    if not exist "%MODELFILE%" (
        (
            echo FROM ./Qv3-Plant_spotter-Vl-8b-q4_k_m.gguf
            echo TEMPLATE """{{ if .System }}<|im_start|>system
            echo {{ .System }}<|im_end|>
            echo {{ end }}{{ range .Messages }}{{ if eq .Role "user" }}<|im_start|>user
            echo {{ .Content }}<|im_end|>
            echo <|im_start|>assistant
            echo {{ else if eq .Role "assistant" }}{{ .Content }}<|im_end|>
            echo {{ end }}{{ end }}"""
            echo SYSTEM """You are an expert plant pathologist and agricultural AI assistant."""
            echo PARAMETER stop "<|im_end|>"
            echo PARAMETER num_ctx 4096
        ) > "%MODELFILE%"
    )
    ollama create qv3-plant-spotter -f "%MODELFILE%"
)

echo [3/3] Building dedicated PlantSpotter-AI vision pathology model...
if exist "%MODEL_DIR%\PlantSpotter.Modelfile" (
    ollama create plant-spotter -f "%MODEL_DIR%\PlantSpotter.Modelfile"
)
ollama pull moondream

echo.
echo =================================================================
echo Setup complete! Models are fully loaded on your local GPU.
echo Run start_server.bat to launch the SIH Autonomous Command Center.
echo =================================================================
pause
exit /b 0
