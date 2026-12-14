#!/usr/bin/env python3
"""Verify the restored Split-Canvas Workbench + baoyu-design tokens + Animate UI spring motion against live backend APIs."""
from __future__ import annotations
import json
import os
import re
import subprocess
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HTML = (ROOT / "frontend" / "index.html").read_text(encoding="utf-8")
TOKENS_CSS = (ROOT / "frontend" / "css" / "tokens.css").read_text(encoding="utf-8")
CSS = (ROOT / "frontend" / "css" / "app.css").read_text(encoding="utf-8")
JS_APP = (ROOT / "frontend" / "js" / "app.js").read_text(encoding="utf-8")
JS_MOTION = (ROOT / "frontend" / "js" / "motion.js").read_text(encoding="utf-8")
JS_FMT = (ROOT / "frontend" / "js" / "formatters.js").read_text(encoding="utf-8")
JS_API = (ROOT / "frontend" / "js" / "api.js").read_text(encoding="utf-8")
JS_NOTI = (ROOT / "frontend" / "js" / "notifications.js").read_text(encoding="utf-8")
JS_MAP = (ROOT / "frontend" / "js" / "map3d.js").read_text(encoding="utf-8")
DESIGN_MD = (ROOT / "frontend" / "DESIGN.md").read_text(encoding="utf-8")

BIN = ROOT / "build" / ("bus_dispatch.exe" if os.name == "nt" else "bus_dispatch")
DB = ROOT / "build" / "verify_redesign.db"
PORT = 18777
BASE = f"http://127.0.0.1:{PORT}"


def req(path: str, form: dict[str, str] | None = None):
    if form is None:
        r = urllib.request.Request(BASE + path)
    else:
        r = urllib.request.Request(BASE + path, data=urllib.parse.urlencode(form).encode("utf-8"), method="POST")
    with urllib.request.urlopen(r, timeout=5) as resp:
        return resp.read().decode("utf-8")


def main():
    # Static Split-Canvas Workbench, baoyu-design tokens, Animate UI spring motion, Incident Log, CSV Audit checks
    assert 'class="workbench-shell"' in HTML and 'id="appSidebar"' not in HTML
    assert 'id="opsTabsBar"' in HTML and "Đội xe &amp; Chuyến" in HTML and "Cơ sở &amp; Hàng đợi" in HTML and "Tuyến &amp; Sự cố" in HTML and "Nhật ký điều phối" in HTML
    assert 'data-ops-tab="logs"' in HTML and 'id="panel-logs"' in HTML
    assert 'id="routesSubTabsBar"' in HTML and 'data-routes-subtab="INCIDENTS"' in HTML
    assert 'id="incidentLogSection"' in HTML and 'id="incidentLogTable"' in HTML
    assert "Thời điểm" in HTML and "Trạm sự cố" in HTML and "Phút chậm" in HTML and "Chuyến bị ảnh hưởng" in HTML
    assert 'id="confirmModal"' in HTML and "confirmAction(" in JS_APP and "springDialogClose" in JS_MOTION
    assert 'href="/css/tokens.css"' in HTML and 'type="module"' in HTML and "validateTripInput" in JS_API
    assert "baoyu-design" in DESIGN_MD and "Animate UI" in DESIGN_MD
    assert "--cat-route-1" in TOKENS_CSS and 'html[data-theme="light"]' in TOKENS_CSS
    assert "solveSpringSamples" in JS_MOTION and "createMotionHighlight" in JS_MOTION and "playFlipStack" in JS_MOTION and "animateKpiValue" in JS_MOTION
    assert ".motion-highlight-pill" in CSS
    assert "Trường Đại học A" in HTML and "Giảng đường" not in HTML and "Tòa nhà" not in HTML
    for i in range(1, 6):
        assert f"Cơ sở {i}" in JS_FMT, f"Missing Cơ sở {i} mapping"
    assert "SCHOOL_DISPLAY_NAME = 'Trường Đại học A'" in JS_FMT
    js_without_norm = re.sub(r"export function normalizeBackendMessage\(.*?\n\}", "", JS_FMT, flags=re.S)
    assert "DHQG-HCM" not in js_without_norm and "Giảng đường" not in js_without_norm and "Tòa nhà" not in js_without_norm
    assert 'id="themeToggle"' in HTML and "localStorage.setItem(THEME_STORAGE_KEY" in JS_APP
    assert 'id="autoRunToggle"' in HTML and 'id="stepToastRegion"' in HTML and 'id="stepToastStack"' in HTML
    assert 'id="dispatchLogPanel"' in HTML and 'id="dispatchLogList"' in HTML and 'id="clearDispatchLogBtn"' in HTML
    assert 'id="csvAuditTableWrap"' in HTML and 'id="csvAuditTbody"' in HTML and 'id="reloadCsvBtn"' in HTML
    assert "Dữ liệu gốc trong CSV" in HTML and "Nguyên nhân loại bỏ" in HTML
    assert "MAX_VISIBLE_TOASTS = 2" in JS_NOTI and "bottom: 16px;" in CSS and "right: 18px;" in CSS
    assert 'id="objectInspector"' in HTML and "function selectObject(" in JS_APP
    assert "kind === 'route'" in JS_APP and 'id="stepSimBtn"' in HTML and 'id="notifToggleBtn"' in HTML
    assert "road-segment-congested" in CSS and "ROAD_LANE_OFFSET = 7" in JS_MAP
    print("REDESIGN_STATIC|PASS|Split-Canvas Workbench, baoyu-design tokens.css, Animate UI motion.js, Nhật ký sự cố, Bảng CSV, Confirm Modal")

    if not BIN.exists():
        raise SystemExit(f"Missing {BIN}")
    for suf in ("", "-journal", "-wal", "-shm", ".backup-legacy", ".backup-before-route-update"):
        Path(str(DB) + suf).unlink(missing_ok=True)

    proc = subprocess.Popen([str(BIN), "--port", str(PORT), "--db", str(DB), "--frontend", "frontend"],
                            cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        for _ in range(50):
            try:
                req("/api/dashboard")
                break
            except Exception:
                time.sleep(0.1)
        else:
            raise RuntimeError("Server did not start")

        assert "Trường Đại học A" in req("/")
        assert 'html[data-theme="light"]' in req("/css/tokens.css")
        assert ".workbench-shell" in req("/css/app.css")
        assert "createMotionHighlight" in req("/js/motion.js")
        assert "NotificationCenter" in req("/js/notifications.js")
        assert "CAMPUS_NAME_MAP" in req("/js/formatters.js")
        assert "renderMap" in req("/js/map3d.js")
        assert "validateTripInput" in req("/js/api.js")

        d = json.loads(req("/api/dashboard"))
        assert len(d["stations"]) == 5 and len(d["routes"]) == 3 and len(d["trips"]) == 5
        assert all(t["capacity"] == 25 for t in d["trips"])
        assert d["automatic"] is False
        seq0 = d["latestLogSeq"]
        time.sleep(1.5)
        p0 = json.loads(req("/api/dashboard"))
        assert p0["latestLogSeq"] == seq0

        r1 = json.loads(req("/api/autorun", {"enabled": "true"}))
        assert r1["dashboard"]["automatic"] is True
        time.sleep(1.5)
        r2 = json.loads(req("/api/dashboard"))
        assert r2["latestLogSeq"] > seq0

        p1 = json.loads(req("/api/autorun", {"enabled": "false"}))
        assert p1["dashboard"]["automatic"] is False
        seq1 = p1["dashboard"]["latestLogSeq"]
        time.sleep(1.5)
        p2 = json.loads(req("/api/dashboard"))
        assert p2["latestLogSeq"] == seq1

        reg = json.loads(req("/api/register", {"personId": "RD01", "name": "Test User", "type": "FACULTY", "stationId": "A", "destinationStationId": "B"}))
        assert reg["success"]
        can = json.loads(req("/api/cancel", {"personId": "RD01"}))
        assert can["success"]
        mode = json.loads(req("/api/mode", {"mode": "FIFO"}))
        assert mode["dashboard"]["mode"] == "FIFO"
        traf = json.loads(req("/api/traffic", {"stationId": "B", "delayMinutes": "4"}))
        assert traf["success"] and traf["dashboard"]["trafficCount"] == 1
        inc = json.loads(req("/api/traffic/log"))
        assert inc["count"] == 1 and inc["incidents"][0]["stationId"] == "B" and inc["incidents"][0]["delayMinutes"] == 4
        assert inc["incidents"][0]["timestamp"] and len(inc["incidents"][0]["affectedTrips"]) >= 1

        csv_res = json.loads(req("/api/import", {"csv": "trip_id,bus_id,route_id,school_code,departure_time,free_seats\nRD-11,CX11,C01,DHQG-HCM,09:00,25\nRD-12,CX12,C01,BAD,09:10,25\nRD-13,CX12,C01,DHQG-HCM,99:99,25\n"}))
        assert csv_res["success"] and "Đã nhập 1 chuyến; bỏ qua 2 dòng lỗi" in csv_res["message"]
        rep = csv_res.get("importReport")
        assert rep and rep["imported"] == 1 and rep["skipped"] == 2 and len(rep["errors"]) == 2
        save_res = json.loads(req("/api/save", {}))
        assert save_res["success"]
        print("REDESIGN_LIVE_HTTP|PASS|Toàn bộ ES Modules + /api/traffic/log + importReport CSV + autorun + SQLite hoạt động thực tế")
    finally:
        proc.terminate()
        try:
            proc.wait(timeout=4)
        except subprocess.TimeoutExpired:
            proc.kill()
        for suf in ("", "-journal", "-wal", "-shm", ".backup-legacy", ".backup-before-route-update"):
            Path(str(DB) + suf).unlink(missing_ok=True)


if __name__ == "__main__":
    main()
