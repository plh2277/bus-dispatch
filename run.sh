#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

FORCE_REBUILD=0
OPEN_BROWSER=1
CUSTOM_PORT=""
CUSTOM_DB=""
EXTRA_ARGS=()

while [[ $# -gt 0 ]]; do
  case "$1" in
    --rebuild)
      FORCE_REBUILD=1
      shift
      ;;
    --no-browser)
      OPEN_BROWSER=0
      shift
      ;;
    --port)
      if [[ $# -ge 2 ]]; then
        CUSTOM_PORT="$2"
        shift 2
      else
        shift
      fi
      ;;
    --db)
      if [[ $# -ge 2 ]]; then
        CUSTOM_DB="$2"
        shift 2
      else
        shift
      fi
      ;;
    *)
      EXTRA_ARGS+=("$1")
      shift
      ;;
  esac
done

# Ho tro ca Linux/macOS lan Windows (Git Bash / MSYS2)
IS_WIN=0
case "$(uname -s 2>/dev/null || echo "")" in
  MINGW*|MSYS*|CYGWIN*) IS_WIN=1 ;;
esac

if [[ "$IS_WIN" -eq 1 ]]; then
  for d in /c /d /e /f /g; do
    for sub in msys64/ucrt64/bin msys64/mingw64/bin msys64/clang64/bin; do
      if [[ -f "$d/$sub/libsqlite3-0.dll" ]]; then
        export PATH="$d/$sub:$PATH"
        break 2
      fi
    done
  done
  BIN="build/bus_dispatch.exe"
else
  BIN="build/bus_dispatch"
fi

if [[ "$FORCE_REBUILD" -eq 1 || ! -x "$BIN" ]]; then
  echo "[..] Dang bien dich may chu C++17 ($BIN)..."
  mkdir -p build
  if [[ "$IS_WIN" -eq 1 ]]; then
    g++ -std=c++17 -O2 -Ibackend/include backend/src/engine.cpp backend/src/storage.cpp backend/src/server.cpp backend/src/main.cpp -lsqlite3 -lws2_32 -o "$BIN"
  else
    make
  fi
fi

PORT="${CUSTOM_PORT:-8080}"
if [[ -z "$CUSTOM_PORT" ]] && command -v python3 >/dev/null 2>&1; then
  PORT="$(python3 -c '
import socket
for p in range(8080, 8100):
    with socket.socket() as s:
        try:
            s.bind(("127.0.0.1", p))
            print(p)
            break
        except OSError:
            pass
' || echo 8080)"
  if [[ "$PORT" != "8080" ]]; then
    echo "[!] Cong 8080 dang ban, tu dong chuyen sang cong $PORT."
  fi
fi

if [[ -n "$CUSTOM_DB" ]]; then
  DB_PATH="$CUSTOM_DB"
elif [[ "$PORT" == "8080" ]]; then
  DB_PATH="data/bus_dispatch.db"
else
  DB_PATH="data/bus_dispatch_${PORT}.db"
fi

URL="http://127.0.0.1:$PORT"
echo "[OK] Khoi dong Campus Bus tai $URL (CSDL: $DB_PATH, Ctrl+C de dung)..."

if [[ "$OPEN_BROWSER" -eq 1 ]]; then
  (
    sleep 1
    if command -v xdg-open >/dev/null 2>&1; then
      xdg-open "$URL" >/dev/null 2>&1 || true
    elif command -v open >/dev/null 2>&1; then
      open "$URL" >/dev/null 2>&1 || true
    elif [[ "$IS_WIN" -eq 1 ]]; then
      cmd.exe /c start "" "$URL" >/dev/null 2>&1 || true
    fi
  ) &
fi

exec "./$BIN" --port "$PORT" --db "$DB_PATH" --frontend frontend "${EXTRA_ARGS[@]}"
