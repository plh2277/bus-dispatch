@echo off
setlocal EnableExtensions EnableDelayedExpansion
chcp 65001 >nul
title Campus Bus - Truong Dai hoc A
cd /d "%~dp0"

echo ============================================================
echo   CAMPUS BUS - He thong dieu phoi xe buyt noi bo (DH A)
echo ============================================================
echo.

:: 1. Tu dong tim MSYS2 / MinGW (cho g++ va libsqlite3-0.dll) tren cac o dia
set "MSYS_BIN="
for %%D in (C D E F G) do (
    if not defined MSYS_BIN (
        for %%S in (msys64\ucrt64\bin msys64\mingw64\bin msys64\clang64\bin mingw64\bin) do (
            if not defined MSYS_BIN (
                if exist "%%D:\%%S\libsqlite3-0.dll" (
                    set "MSYS_BIN=%%D:\%%S"
                    set "PATH=%%D:\%%S;!PATH!"
                )
            )
        )
    )
)
if defined MSYS_BIN (
    echo [OK] Da tim thay moi truong C++/SQLite: !MSYS_BIN!
)

:: 2. Doc tham so tuy chon (--rebuild, --no-browser, --port N, --resume, ...)
set "FORCE_REBUILD=0"
set "OPEN_BROWSER=1"
set "CUSTOM_PORT="
set "CUSTOM_DB="
set "EXTRA_ARGS="

:parse_args
if "%~1"=="" goto :args_done
if /I "%~1"=="--rebuild" (
    set "FORCE_REBUILD=1"
    shift
    goto :parse_args
)
if /I "%~1"=="--no-browser" (
    set "OPEN_BROWSER=0"
    shift
    goto :parse_args
)
if /I "%~1"=="--port" (
    if not "%~2"=="" (
        set "CUSTOM_PORT=%~2"
        shift
        shift
        goto :parse_args
    )
)
if /I "%~1"=="--db" (
    if not "%~2"=="" (
        set "CUSTOM_DB=%~2"
        shift
        shift
        goto :parse_args
    )
)
set "EXTRA_ARGS=!EXTRA_ARGS! %1"
shift
goto :parse_args
:args_done

:: 3. Tu dong bien dich neu chua co build\bus_dispatch.exe, ma nguon C++ moi hon, hoac duoc yeu cau --rebuild
set "EXE_PATH=build\bus_dispatch.exe"
if not exist "%EXE_PATH%" set "FORCE_REBUILD=1"
if exist "%EXE_PATH%" if "%FORCE_REBUILD%"=="0" (
    for /f "usebackq delims=" %%R in (`powershell -NoProfile -ExecutionPolicy Bypass -Command "$exe=(Get-Item '%EXE_PATH%').LastWriteTimeUtc; $newer=Get-ChildItem -Path 'backend' -Recurse -Include *.cpp,*.hpp | Where-Object { $_.LastWriteTimeUtc -gt $exe } | Select-Object -First 1; if($newer){ '1' } else { '0' }"`) do (
        if "%%R"=="1" (
            echo [*] Phat hien ma nguon C++ da cap nhat - tu dong bien dich lai...
            set "FORCE_REBUILD=1"
        )
    )
)

if "%FORCE_REBUILD%"=="1" (
    echo [..] Dang bien dich may chu C++17 ^(%EXE_PATH%^)...
    where g++ >nul 2>&1
    if errorlevel 1 (
        echo.
        echo [LOI] Khong tim thay trinh bien dich g++.
        echo Hay cai MSYS2 ^(https://www.msys2.org^) roi chay trong MSYS2 UCRT64:
        echo   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sqlite3
        echo.
        pause
        exit /b 1
    )
    if not exist "build" mkdir "build"
    g++ -std=c++17 -O2 -Ibackend/include backend/src/engine.cpp backend/src/storage.cpp backend/src/server.cpp backend/src/main.cpp -lsqlite3 -lws2_32 -o "%EXE_PATH%"
    if errorlevel 1 (
        echo.
        echo [LOI] Bien dich that bai. Kiem tra thong bao loi o tren.
        pause
        exit /b 1
    )
    echo [OK] Bien dich thanh cong.
)

:: 4. Chon cong ranh (mac dinh 8080; neu 8080 dang ban thi tu chuyen sang 8081..8099)
if defined CUSTOM_PORT (
    set "PORT=%CUSTOM_PORT%"
) else (
    set "PORT=8080"
    for /f "usebackq delims=" %%P in (`powershell -NoProfile -ExecutionPolicy Bypass -Command "$p=8080; while($p -lt 8100){ try { $l=[System.Net.Sockets.TcpListener]::new([System.Net.IPAddress]::Loopback,$p); $l.Start(); $l.Stop(); Write-Output $p; break } catch { $p++ } }"`) do (
        set "PORT=%%P"
    )
    if not "!PORT!"=="8080" (
        echo [*] Cong 8080 dang duoc su dung, tu dong chuyen sang cong !PORT!.
    )
)

if defined CUSTOM_DB (
    set "DB_PATH=%CUSTOM_DB%"
) else if "!PORT!"=="8080" (
    set "DB_PATH=data\bus_dispatch.db"
) else (
    set "DB_PATH=data\bus_dispatch_!PORT!.db"
)

echo [OK] Dang khoi dong may chu tai: http://127.0.0.1:!PORT!
echo [OK] Tep CSDL SQLite cho phien nay: !DB_PATH!
if "%OPEN_BROWSER%"=="1" (
    echo [i]  Trinh duyet se tu dong mo ngay khi may chu san sang.
    start "" /min powershell -NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -Command "for($i=0;$i -lt 30;$i++){ Start-Sleep -Milliseconds 300; try { $r=Invoke-WebRequest -UseBasicParsing -Uri 'http://127.0.0.1:!PORT!/api/dashboard' -TimeoutSec 1; if($r.StatusCode -eq 200){ Start-Process 'http://127.0.0.1:!PORT!'; break } } catch {} }"
)
echo [i]  Nhan Ctrl+C hoac dong cua so nay de tat chuong trinh.
echo.

"%EXE_PATH%" --port !PORT! --db "!DB_PATH!" --frontend frontend!EXTRA_ARGS!
set "EXIT_CODE=%ERRORLEVEL%"

echo.
if not "%EXIT_CODE%"=="0" (
    echo [LOI] May chu dung voi ma loi %EXIT_CODE%.
    pause
)
endlocal & exit /b %EXIT_CODE%
