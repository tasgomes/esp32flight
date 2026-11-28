@echo off
setlocal
cd /d "%~dp0"

set "PATH=C:\Python313;C:\Program Files\Git\cmd;%PATH%"

call "C:\Espressif\frameworks\esp-idf-v5.5.6\export.bat"
if errorlevel 1 goto :done

if not exist "build-elecrow10" mkdir "build-elecrow10"
if not exist "build-elecrow10\sdkconfig.elecrow10" (
    copy /Y "sdkconfig.elecrow10" "build-elecrow10\sdkconfig.elecrow10" >nul
)

if "%~1"=="" (
    idf.py -B build-elecrow10 -DIDF_TARGET=esp32p4 -DSDKCONFIG=build-elecrow10/sdkconfig.elecrow10 build
) else (
    idf.py -B build-elecrow10 -DIDF_TARGET=esp32p4 -DSDKCONFIG=build-elecrow10/sdkconfig.elecrow10 %*
)

:done
exit /b %ERRORLEVEL%
