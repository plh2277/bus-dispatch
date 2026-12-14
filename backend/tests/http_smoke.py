#!/usr/bin/env python3
"""HTTP + automatic simulation + auto-run toggle + backend step logs + SQLite restart smoke test."""
from __future__ import annotations
import json
import os
import subprocess
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN_CANDIDATES = [
    ROOT / "build" / ("bus_dispatch.exe" if os.name == "nt" else "bus_dispatch"),
    ROOT / "build" / "bus_dispatch",
]
BIN = next((p for p in BIN_CANDIDATES if p.exists()), BIN_CANDIDATES[0])
DB = ROOT / "build" / "http_smoke.db"
PORT = 18765
BASE = f"http://127.0.0.1:{PORT}"


def request(path: str, form: dict[str, str] | None = None):
    if form is None:
        req = urllib.request.Request(BASE + path)
    else:
        data = urllib.parse.urlencode(form).encode("utf-8")
        req = urllib.request.Request(BASE + path, data=data, method="POST")
    with urllib.request.urlopen(req, timeout=5) as response:
        payload = response.read().decode("utf-8")
        return payload, response.headers.get("Content-Type", "")


def start_server(resume: bool = False):
    cmd = [str(BIN), "--port", str(PORT), "--db", str(DB), "--frontend", "frontend"]
    if resume:
        cmd.append("--resume")
    proc = subprocess.Popen(
        cmd,
        cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
    )
    for _ in range(60):
        if proc.poll() is not None:
            raise RuntimeError("HTTP server exited before becoming ready")
        try:
            request("/api/dashboard")
            return proc
        except Exception:
            time.sleep(0.1)
    proc.terminate()
    raise RuntimeError("HTTP server did not start")


def stop_server(proc):
    proc.terminate()
    try:
        proc.wait(timeout=4)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait(timeout=4)


def main():
    if not BIN.exists():
        raise SystemExit(f"Chưa build binary ({BIN}). Chạy build trước.")
    for suffix in ("", "-journal", "-wal", "-shm", ".backup-legacy", ".backup-before-route-update"):
        Path(str(DB) + suffix).unlink(missing_ok=True)

    proc = start_server()
    try:
        html, _ = request("/")
        css_tokens, _ = request("/css/tokens.css")
        css, _ = request("/css/app.css")
        js, _ = request("/js/app.js")
        js_motion, _ = request("/js/motion.js")
        js_map, _ = request("/js/map3d.js")
        js_fmt, _ = request("/js/formatters.js")
        js_noti, _ = request("/js/notifications.js")
        js_api, _ = request("/js/api.js")
        csv, csv_ct = request("/data/trips_sample.csv")
        assert "text/csv" in csv_ct, csv_ct
        css_all = css_tokens + css
        js_all = js + js_motion + js_map + js_fmt + js_noti + js_api

        # UI static & modular ES-module serving checks (Split-Canvas Workbench + baoyu-design + Animate UI)
        assert 'id="campusMap"' in html and "3 tuyến · 5 cơ sở" in html
        assert 'class="workbench-shell"' in html and 'id="appSidebar"' not in html
        assert 'id="opsTabsBar"' in html and "Tuyến &amp; Sự cố" in html and "Nhật ký sự cố kẹt xe" in html
        assert 'id="incidentLogSection"' in html and 'id="confirmModal"' in html and 'id="stepToastRegion"' in html
        assert 'id="themeToggle"' in html and 'html[data-theme="light"]' in css_tokens
        assert "solveSpringSamples" in js_motion and "createMotionHighlight" in js_motion and ".motion-highlight-pill" in css
        assert "THEME_STORAGE_KEY" in js and "localStorage.setItem(THEME_STORAGE_KEY" in js
        assert 'id="autoRunToggle"' in html and "/api/autorun" in js
        assert 'id="dispatchLogPanel"' in html and 'id="clearDispatchLogBtn"' in html and "/api/logs?since=" in js
        assert "/api/traffic/log" in js and "MAX_DISPATCH_LOGS = 200" in js and "syncConnectionState(false" in js
        assert 'id="mapCampusContent" transform="translate(125 90)"' in html
        assert html.index('id="mapTerrainLayer"') < html.index('id="mapCampusContent"')
        assert len(css_all) > 2000 and len(csv) > 50
        assert "renderMap(data" in js and "setInterval(refresh, 250)" in js
        assert "Đường 2 chiều (2 làn riêng)" in html and "Đường một chiều" not in html and "congestedBadge" in html
        assert "CONGESTED" in js_all and "road-arrow-two" in js_map and "road-arrow-one" not in js_all and ".status.CONGESTED" in css
        assert "road-lane two-way-lane lane-a" in js_map and "road-lane two-way-lane lane-b" in js_map
        assert "linePath(start, finish, -ROAD_LANE_OFFSET)" in js_map and "pointOnRoadLane(from, to, progress, -ROAD_LANE_OFFSET)" in js_map
        assert 'id="mapDepotsLayer"' in html and 'data-map-layer="depots"' in html
        assert 'BUS_DEPOTS' in js_map and 'renderDepotLayer(data, points)' in js_map and 'renderRouteItineraries(data, points' in js_map
        assert "school_code,departure_time,free_seats" in html and "DHQG-HCM" in csv
        assert "updateSelectOptionsPreservingSelection" in js_fmt and "validateTripInput" in js_api
        print("HTTP_UI_STATIC|PASS|Split-Canvas Workbench, baoyu-design tokens, Animate UI motion, ES Modules, Sáng/Tối, Nhật ký sự cố")

        # MAP-01 & seed verification: 5 buildings closed loop, 3 routes, 5 buses, 25 capacity
        dashboard, _ = request("/api/dashboard")
        d = json.loads(dashboard)
        assert len(d["stations"]) == 5, len(d["stations"])
        assert [s["id"] for s in d["stations"]] == ["A", "B", "C", "D", "E"]
        assert len(d["routes"]) == 3, len(d["routes"])
        assert [r["id"] for r in d["routes"]] == ["C01", "C02", "C03"]
        assert len(d["trips"]) == 5, len(d["trips"])
        route_loads = {route["id"]: sum(1 for trip in d["trips"] if trip["routeId"] == route["id"]) for route in d["routes"]}
        assert all(1 <= count <= 2 for count in route_loads.values()), route_loads
        assert d["automatic"] is False
        assert d["simElapsedSeconds"] == 0
        time.sleep(2)
        assert json.loads(request("/api/dashboard")[0])["simElapsedSeconds"] == 0
        request("/api/autorun", {"enabled": "true"})
        assert all(t["capacity"] == 25 and t["status"] == "STOPPED" for t in d["trips"])
        assert all(t["schoolCode"] == "DHQG-HCM" for t in d["trips"])
        assert d["onboardCount"] == 25 and d["waitingCount"] == 30
        assert all(t["freeSeats"] + t["passengers"] == 25 for t in d["trips"])
        assert all(s["name"].startswith(("Giảng đường ", "Tòa nhà ")) for s in d["stations"])
        print("HTTP_SEED_SCALE|PASS|5 công trình vòng kín, 3 tuyến, 5 xe (25 chỗ/xe), 25 khách trên xe, 30 khách chờ")

        # SIM-01 & LOG-01: Auto-run ON advances simulation and emits real backend events
        moving_seen = False
        logs_data = {}
        moving_data = {}
        deadline = time.time() + 4.0
        while time.time() < deadline:
            moving_data = json.loads(request("/api/dashboard")[0])
            logs_data = json.loads(request("/api/logs?since=0")[0])
            if any(t["status"] == "MOVING" for t in moving_data["trips"]):
                moving_seen = True
            has_step = any(ev["type"] == "STEP_START" for ev in logs_data["events"])
            has_depart = any(ev["type"] == "TRIP_DEPART" for ev in logs_data["events"])
            if moving_data["simElapsedSeconds"] > 0 and has_step and has_depart and (moving_seen or has_depart):
                break
            time.sleep(0.15)
        else:
            raise AssertionError(f"Auto-run did not emit STEP_START/TRIP_DEPART within 4s: {moving_data.get('simElapsedSeconds')}, events={len(logs_data.get('events', []))}")
        assert logs_data["autoRun"] is True and len(logs_data["events"]) > 0
        seqs = [ev["seq"] for ev in logs_data["events"]]
        assert seqs == sorted(seqs) and len(set(seqs)) == len(seqs)
        assert any(ev["type"] == "STEP_START" for ev in logs_data["events"])
        assert any(ev["type"] == "TRIP_DEPART" for ev in logs_data["events"])
        print("HTTP_SIM01_LOG01|PASS|tự động chạy tiến bước thật và phát log backend đúng thứ tự")

        # SIM-02 & LOG-02: Disable auto-run -> stops progression, preserves state, no fake logs
        pause_raw, _ = request("/api/autorun", {"enabled": "false"})
        pause_res = json.loads(pause_raw)
        assert pause_res["success"] and pause_res["dashboard"]["automatic"] is False
        snap1 = pause_res["dashboard"]
        seq_paused = snap1["latestLogSeq"]
        step_paused = snap1["simStepCount"]
        time.sleep(3.2)
        snap2_raw, _ = request("/api/dashboard")
        snap2 = json.loads(snap2_raw)
        assert snap2["automatic"] is False
        assert snap2["simStepCount"] == step_paused
        assert snap2["simElapsedSeconds"] == snap1["simElapsedSeconds"]
        assert snap2["latestLogSeq"] == seq_paused
        assert [(t["id"], t["currentStation"], t["secondsToNextStop"], t["dwellRemaining"]) for t in snap2["trips"]] == \
               [(t["id"], t["currentStation"], t["secondsToNextStop"], t["dwellRemaining"]) for t in snap1["trips"]]
        logs_delta = json.loads(request(f"/api/logs?since={seq_paused}")[0])
        assert logs_delta["events"] == [] and logs_delta["autoRun"] is False
        print("HTTP_SIM02_LOG02|PASS|tắt tự động chạy dừng tiến bước, giữ nguyên trạng thái và không sinh log giả")

        # SIM-03: Re-enable auto-run -> resumes from paused state without resetting or duplicating
        resume_raw, _ = request("/api/autorun", {"enabled": "true"})
        resume_res = json.loads(resume_raw)
        assert resume_res["success"] and resume_res["dashboard"]["automatic"] is True
        time.sleep(2.4)
        after_resume = json.loads(request("/api/dashboard")[0])
        assert after_resume["simStepCount"] > step_paused
        assert after_resume["latestLogSeq"] > seq_paused
        print("HTTP_SIM03|PASS|bật lại tự động chạy tiếp tục từ trạng thái dừng")

        # Pause simulation before deterministic REST CRUD / registration / traffic checks
        request("/api/autorun", {"enabled": "false"})
        arrived = json.loads(request("/api/dashboard")[0])
        station_id = arrived["trips"][0]["currentStation"]
        dest_station = next(s["id"] for s in arrived["stations"] if s["id"] != station_id)
        reg = json.loads(request("/api/register", {
            "personId": "HTTP001", "name": "Nguyen Van Test",
            "type": "STUDENT", "stationId": station_id, "destinationStationId": dest_station,
        })[0])
        assert reg["success"], reg
        assigned = next(
            entry for station in reg["dashboard"]["stations"]
            for entry in station["waiting"] if entry["personId"] == "HTTP001"
        )
        assert assigned["assignedTripId"] and assigned["destination"]
        print("HTTP_REG01|PASS|đăng ký chờ xe và phân công ngẫu nhiên")

        # REG-02: Create, update, delete trip
        cr = json.loads(request("/api/trip/create", {
            "tripId": "HTTP-T99", "busId": "CX11", "routeId": "C01", "departureTime": "11:00", "freeSeats": "25"
        })[0])
        assert cr["success"] and any(t["id"] == "HTTP-T99" for t in cr["dashboard"]["trips"])
        dl = json.loads(request("/api/trip/delete", {"tripId": "HTTP-T99"})[0])
        assert dl["success"] and all(t["id"] != "HTTP-T99" for t in dl["dashboard"]["trips"])
        print("HTTP_REG02|PASS|thêm và xóa chuyến qua backend")

        # REG-06: CSV import valid + invalid school_code
        csv_payload = (
            "trip_id,bus_id,route_id,school_code,departure_time,free_seats\n"
            "HTTP-CSV-01,CX11,C01,DHQG-HCM,10:00,25\n"
            "HTTP-CSV-02,CX12,C02,UNKNOWN-SCHOOL,10:10,25\n"
        )
        imported = json.loads(request("/api/import", {"csv": csv_payload})[0])
        assert imported["success"] and "Đã nhập 1 chuyến; bỏ qua 1 dòng lỗi" in imported["message"]
        log_data = json.loads(request("/api/logs?since=0")[0])
        assert any("UNKNOWN-SCHOOL" in item["raw"] and "Mã trường không tồn tại" in item["reason"] for item in log_data["importErrors"])
        print("HTTP_REG06|PASS|nhập CSV hợp lệ và báo lỗi mã trường sai")

        # REG-04: Traffic simulation
        td = json.loads(request("/api/dashboard")[0])
        candidate = next((x for x in td["trips"] if x["status"] == "MOVING"), td["trips"][0])
        traffic_trip_id = candidate["id"]
        if candidate["status"] == "STOPPED":
            request("/api/tick", {"seconds": str(max(1, candidate["dwellRemaining"]))})
            candidate = next(x for x in json.loads(request("/api/dashboard")[0])["trips"] if x["id"] == traffic_trip_id)
        traffic_target = candidate["nextStation"]
        traffic = json.loads(request("/api/traffic", {"stationId": traffic_target, "delayMinutes": "5"})[0])
        assert traffic["success"] and traffic["dashboard"]["trafficCount"] == 1
        affected_trip = next(x for x in traffic["dashboard"]["trips"] if x["id"] == traffic_trip_id)
        assert affected_trip["status"] == "CONGESTED" and affected_trip["trafficAffected"]
        inc_log = json.loads(request("/api/traffic/log")[0])
        assert inc_log["count"] == 1 and len(inc_log["incidents"]) == 1
        assert inc_log["incidents"][0]["stationId"] == traffic_target and inc_log["incidents"][0]["delayMinutes"] == 5
        assert inc_log["incidents"][0]["timestamp"] and traffic_trip_id in inc_log["incidents"][0]["affectedTrips"]
        print("HTTP_REG04|PASS|giả lập kẹt xe, cập nhật ETA và ghi nhận Nhật ký sự cố /api/traffic/log")

        # REG-03 & REG-05: FIFO + SQLite save
        assert json.loads(request("/api/mode", {"mode": "FIFO"})[0])["dashboard"]["mode"] == "FIFO"
        assert json.loads(request("/api/save", {})[0])["success"]
        print("HTTP_REG03_SAVE|PASS|chuyển FIFO và lưu SQLite")
    finally:
        stop_server(proc)

    # REG-05: SQLite restart recovery when explicitly opted in via --resume
    proc = start_server(resume=True)
    try:
        restored = json.loads(request("/api/dashboard")[0])
        assert any(p["id"] == "HTTP001" for p in restored["people"])
        assert restored["mode"] == "FIFO" and restored["trafficCount"] == 1
        assert len(restored["stations"]) == 5 and len(restored["routes"]) == 3 and len(restored["trips"]) >= 6
        restored_csv_trip = next(t for t in restored["trips"] if t["id"] == "HTTP-CSV-01")
        assert restored_csv_trip["schoolCode"] == "DHQG-HCM"
        restored_inc = json.loads(request("/api/traffic/log")[0])
        assert restored_inc["count"] == 1 and restored_inc["incidents"][0]["timestamp"] and len(restored_inc["incidents"][0]["affectedTrips"]) >= 1
        print("HTTP_REG05|PASS|khởi động lại với --resume phục hồi đầy đủ SQLite bao gồm Nhật ký sự cố")
    finally:
        stop_server(proc)

    # REG-05-FRESH: Default startup (without --resume) ALWAYS starts fresh clean session
    proc = start_server(resume=False)
    try:
        fresh = json.loads(request("/api/dashboard")[0])
        assert fresh["mode"] == "PRIORITY" and fresh["trafficCount"] == 0
        assert len(fresh["trips"]) == 5 and all(t["id"] != "HTTP-CSV-01" for t in fresh["trips"])
        assert all(p["id"] != "HTTP001" for p in fresh["people"])
        assert fresh["onboardCount"] == 25 and fresh["waitingCount"] == 30
        print("HTTP_REG05_FRESH|PASS|khởi động mặc định luôn tạo phiên mới sạch, không tiếp nối phiên cũ")
    finally:
        stop_server(proc)
        for suffix in ("", "-journal", "-wal", "-shm", ".backup-legacy", ".backup-before-route-update"):
            Path(str(DB) + suffix).unlink(missing_ok=True)


if __name__ == "__main__":
    main()
