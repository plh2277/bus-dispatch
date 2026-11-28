#!/usr/bin/env python3
"""Regenerate the static campus map preview to match the two-lane Live Map.

The campus coordinates and route edges mirror seedDemoData() in backend/src/engine.cpp.
Run from the repository root: python3 docs/generate_map_preview.py
"""
from __future__ import annotations
import math
from pathlib import Path
import cairosvg
from shapely.geometry import LineString, Polygon
from shapely.ops import unary_union

ROOT = Path(__file__).resolve().parents[1]
SVG_PATH = ROOT / "docs" / "campus-network-preview.svg"
PNG_PATH = ROOT / "docs" / "campus-network-preview.png"

STATIONS = {
    "A": (82, 92, "Giảng đường A"),
    "B": (285, 74, "Giảng đường B"),
    "C": (505, 78, "Giảng đường C"),
    "D": (735, 105, "Tòa nhà D"),
    "E": (900, 230, "Giảng đường E"),
    "F": (805, 414, "Tòa nhà F"),
    "G": (570, 438, "Giảng đường G"),
    "H": (330, 420, "Giảng đường H"),
    "I": (92, 325, "Tòa nhà I"),
    "J": (220, 245, "Giảng đường J"),
    "K": (615, 245, "Tòa nhà K"),
    "L": (390, 245, "Tòa nhà L"),
}
ROUTES = [
    ("C01", "Vòng Tây - Trung tâm", ["A", "B", "K", "L"]),
    ("C02", "Vòng Bắc", ["B", "C", "D", "K"]),
    ("C03", "Vòng Đông Bắc", ["C", "D", "E", "K"]),
    ("C04", "Vòng Đông Nam", ["K", "E", "F", "G"]),
    ("C05", "Vòng Nam - Trung tâm", ["L", "K", "G", "H"]),
    ("C06", "Vòng Tây Nam", ["A", "L", "J", "I"]),
    ("C07", "Vòng Tây - Nam", ["J", "I", "H", "L"]),
]
PALETTE = ["#2875d5", "#d58b24", "#239b75", "#b14f88", "#7857b8", "#3d9dad", "#cc6841"]


def esc(value: str) -> str:
    return value.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def line(a: tuple[float, float], b: tuple[float, float], offset: float = 0) -> str:
    dx, dy = b[0] - a[0], b[1] - a[1]
    length = math.hypot(dx, dy) or 1
    nx, ny = -dy / length, dx / length
    x1, y1 = a[0] + nx * offset, a[1] + ny * offset
    x2, y2 = b[0] + nx * offset, b[1] + ny * offset
    return f"M {x1:.1f} {y1:.1f} L {x2:.1f} {y2:.1f}"


def arrow(a: tuple[float, float], b: tuple[float, float], offset: float, marker: str) -> str:
    dx, dy = b[0] - a[0], b[1] - a[1]
    length = math.hypot(dx, dy) or 1
    ux, uy, nx, ny = dx / length, dy / length, -dy / length, dx / length
    mx = (a[0] + b[0]) / 2 + nx * offset
    my = (a[1] + b[1]) / 2 + ny * offset
    x1, y1, x2, y2 = mx - ux * 21, my - uy * 21, mx + ux * 21, my + uy * 21
    cls = "twoWay" if marker == "twoWayArrow" else "oneWay"
    return (f'<path class="road-arrow {cls}" d="M {x1:.1f} {y1:.1f} L {x2:.1f} {y2:.1f}" '
            f'marker-end="url(#{marker})"/>')


def main() -> None:
    # Every physical road supports both directions, including segments that a
    # configured route currently traverses in only one direction.
    edges: set[tuple[str, str]] = set()
    for _, _, ids in ROUTES:
        for i, from_id in enumerate(ids):
            to_id = ids[(i + 1) % len(ids)]
            edges.add(tuple(sorted((from_id, to_id))))

    parts = ['''<svg xmlns="http://www.w3.org/2000/svg" width="1000" height="520" viewBox="-48 0 1048 520">
<defs>
 <marker id="twoWayArrow" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0 0 L10 5 L0 10Z" fill="#24734f"/></marker>
</defs>
<rect x="-40" y="8" width="1032" height="504" rx="22" fill="#eef5ec"/>
<path d="M35 175 Q250 10 480 165 T965 160" fill="none" stroke="#e4eee0" stroke-width="52" stroke-linecap="round"/>
<path d="M30 360 Q300 510 540 350 T970 365" fill="none" stroke="#e4eee0" stroke-width="44" stroke-linecap="round"/>
<ellipse cx="500" cy="260" rx="120" ry="78" fill="#e4efe3"/>
<text x="500" y="265" text-anchor="middle" font-family="system-ui" font-size="20" font-weight="800" letter-spacing="4" fill="#c0d0c2">CAMPUS</text>
''']

    # Colored route traces are deliberately translucent and sit beneath lane markings.
    for i, (_, name, ids) in enumerate(ROUTES):
        points = [STATIONS[x][:2] for x in ids]
        d = " ".join(("M" if j == 0 else "L") + f" {x} {y}" for j, (x, y) in enumerate(points)) + " Z"
        parts.append(f'<path d="{d}" fill="none" stroke="{PALETTE[i]}" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round" opacity=".22"><title>{esc(name)}</title></path>')

    degree: dict[str, int] = {station_id: 0 for station_id in STATIONS}
    for a_id, b_id in edges:
        degree[a_id] += 1
        degree[b_id] += 1

    two_way_count = len(edges)
    # All junctions are continuous paved intersections. No separate island,
    # pad, ring, or roundabout symbol is drawn at any station.
    def trim_point(station_id: str, other_id: str) -> tuple[float, float]:
        return STATIONS[station_id][:2]

    def shorten_for_markings(a: tuple[float, float], b: tuple[float, float],
                             trim_a: float, trim_b: float) -> str:
        dx, dy = b[0] - a[0], b[1] - a[1]
        length = math.hypot(dx, dy) or 1.0
        ux, uy = dx / length, dy / length
        pa = (a[0] + ux * trim_a, a[1] + uy * trim_a)
        pb = (b[0] - ux * trim_b, b[1] - uy * trim_b)
        return f"M {pa[0]:.1f} {pa[1]:.1f} L {pb[0]:.1f} {pb[1]:.1f}"

    # Build a true geometric union of road strips. Rounded end caps overlap
    # around each station, creating a gently curved, continuous junction. This
    # avoids separate island/pad shapes at ordinary 3- and 4-arm intersections
    # and also keeps the large K junction free of any roundabout ring.
    road_segments: list[tuple[str, str, tuple[float, float], tuple[float, float]]] = []
    for a_id, b_id in sorted(edges):
        a, b = trim_point(a_id, b_id), trim_point(b_id, a_id)
        road_segments.append((a_id, b_id, a, b))

    base_shapes = [LineString([a, b]).buffer(16, cap_style="round", join_style="round", resolution=12)
                   for _, _, a, b in road_segments]
    inner_shapes = [LineString([a, b]).buffer(13, cap_style="round", join_style="round", resolution=12)
                    for _, _, a, b in road_segments]

    def geometry_path(geometry) -> str:
        geoms = list(geometry.geoms) if hasattr(geometry, "geoms") else [geometry]
        chunks: list[str] = []
        for geom in geoms:
            if not isinstance(geom, Polygon):
                continue
            coords = list(geom.exterior.coords)
            if not coords:
                continue
            chunks.append("M " + " L ".join(f"{x:.1f} {y:.1f}" for x, y in coords) + " Z")
            for ring in geom.interiors:
                coords = list(ring.coords)
                chunks.append("M " + " L ".join(f"{x:.1f} {y:.1f}" for x, y in coords) + " Z")
        return " ".join(chunks)

    base_union = unary_union(base_shapes)
    inner_union = unary_union(inner_shapes)
    parts.append(f'<path class="road-base network-pavement" d="{geometry_path(base_union)}" fill="#cbd6cd" fill-rule="evenodd"/>')
    parts.append(f'<path class="network-road-surface" d="{geometry_path(inner_union)}" fill="#fbfdf9" fill-rule="evenodd"/>')

    # Centre dividers stop before junction mouths, leaving the shared paved
    # intersection clear while rounded carriageway edges provide the visual join.
    for a_id, b_id, a, b in road_segments:
        mark_trim_a = 19 if degree[a_id] >= 3 else 0
        mark_trim_b = 19 if degree[b_id] >= 3 else 0
        divider = shorten_for_markings(a, b, mark_trim_a, mark_trim_b)
        parts.append(f'<path d="{divider}" fill="none" stroke="#aebeb1" stroke-width="1.8" stroke-dasharray="5 4" stroke-linecap="round"/>')
        parts.append(arrow(a, b, -7, "twoWayArrow"))
        parts.append(arrow(b, a, -7, "twoWayArrow"))

    # No junction symbol is drawn. All connected arms, including the large
    # six-arm K node, merge into one paved surface with soft curved edges.

    # Depot positions match the two red X marks in the approved screenshot.
    depots = [
        ("NHÀ XE 1", 20, 157, "A", "#239b75"),
        ("NHÀ XE 2", 940, 304, "E", "#3d83bd"),
    ]
    for label, x, y, station_id, accent in depots:
        sx, sy = STATIONS[station_id][:2]
        dx, dy = sx - x, sy - y
        length = math.hypot(dx, dy) or 1
        end_x, end_y = sx - dx / length * 13, sy - dy / length * 13
        parts.append(f'<path d="M{x} {y} L{end_x:.1f} {end_y:.1f}" fill="none" stroke="{accent}" stroke-width="2.5" stroke-dasharray="6 5" opacity=".85"/>')

    # Building / lecture hall markers.
    label_offsets = {
        "A": (12, 29), "B": (12, -32), "C": (12, 20), "D": (12, -13),
        "E": (-112, -13), "F": (12, 34), "G": (12, 22), "H": (12, 22),
        "I": (12, 22), "J": (12, -13), "K": (12, -29), "L": (12, 40),
    }
    for sid, (x, y, name) in STATIONS.items():
        dx, dy = label_offsets[sid]
        tx, ty = x + dx, y + dy
        width = min(150, 34 + len(name) * 5.2)
        parts.append(f'<g class="map-stop"><rect x="{x-4.5}" y="{y-4.5}" width="9" height="9" rx="2.2" fill="#fbfdf9" stroke="#557c68" stroke-width="1.8"/><rect x="{tx-4}" y="{ty-12}" width="{width:.1f}" height="16" rx="4" fill="#fbfcf8" stroke="#dce6dc" stroke-width=".8"/><text x="{tx}" y="{ty}" font-family="system-ui" font-size="10" fill="#354c3f"><tspan font-weight="800" fill="#1e563d">{sid}</tspan><tspan dx="4">{esc(name)}</tspan></text></g>')

    # Sample vehicles are intentionally offset into the direction-specific lane.
    vehicles = [("01", "A", "B", .48, "#2875d5"), ("02", "F", "G", .35, "#d58b24"),
                ("03", "B", "C", .4, "#239b75"), ("04", "K", "B", .4, "#cf3f38"),
                ("05", "C", "D", .56, "#7857b8"), ("06", "E", "K", .4, "#3d9dad"),
                ("07", "K", "G", .5, "#cc6841"), ("08", "L", "J", .35, "#2875d5"),
                ("09", "A", "L", .48, "#d58b24"), ("10", "B", "K", .32, "#239b75")]
    for label, a_id, b_id, progress, color in vehicles:
        a, b = STATIONS[a_id][:2], STATIONS[b_id][:2]
        x = a[0] + (b[0] - a[0]) * progress
        y = a[1] + (b[1] - a[1]) * progress
        dx, dy = b[0] - a[0], b[1] - a[1]
        length = math.hypot(dx, dy) or 1
        x += (-dy / length) * -7
        y += (dx / length) * -7
        halo = '<circle cx="{:.1f}" cy="{:.1f}" r="19" fill="#ffe0dd" stroke="#cf3f38" stroke-width="2"/>'.format(x, y) if label == "04" else ""
        parts.append(f'<g>{halo}<circle cx="{x:.1f}" cy="{y:.1f}" r="13" fill="{color}" stroke="#fff" stroke-width="3"/><text x="{x:.1f}" y="{y+4:.1f}" text-anchor="middle" font-family="system-ui" font-size="8" font-weight="800" fill="#fff">{label}</text></g>')

    # Depot symbols are drawn last so they remain legible above the route network.
    for label, x, y, station_id, accent in depots:
        short_label = label.replace("NHÀ XE", "NHÀ XE")
        parts.append(
            f'<g aria-label="{short_label}">'
            f'<rect x="{x-39}" y="{y-48}" width="78" height="15" rx="4" fill="#103044" stroke="{accent}" stroke-width="1.2"/>'
            f'<text x="{x}" y="{y-37}" text-anchor="middle" font-family="system-ui" font-size="8" font-weight="900" fill="#e8f8ff">{short_label}</text>'
            f'<path d="M{x-28} {y-3} L{x} {y-23} L{x+28} {y-3} Z" fill="{accent}" stroke="#e4fff4" stroke-width="1.1"/>'
            f'<path d="M{x-23} {y-3} H{x+23} V{y+23} H{x-23} Z" fill="#163c4b" stroke="{accent}" stroke-width="1.2"/>'
            f'<rect x="{x-10}" y="{y+4}" width="20" height="19" rx="2" fill="#071923" stroke="#d1f8ea" stroke-width="1"/>'
            f'<path d="M{x} {y+4} V{y+23}" stroke="{accent}" stroke-width="1"/>'
            f'</g>'
        )

    parts.append(f'''<g font-family="system-ui" font-size="11" font-weight="700">
<rect x="22" y="470" width="270" height="30" rx="7" fill="#fbfdf9" stroke="#dce6dc"/>
<path d="M35 480 L67 480" stroke="#24734f" stroke-width="3" marker-end="url(#twoWayArrow)"/><path d="M67 490 L35 490" stroke="#24734f" stroke-width="3" marker-end="url(#twoWayArrow)"/><text x="79" y="488" fill="#28775a">Tất cả đường hai chiều</text>
<text x="970" y="490" text-anchor="end" font-family="system-ui" font-size="10" fill="#748779">{two_way_count} đoạn đường · 2 làn riêng cho mỗi đoạn</text></g></svg>''')
    svg = "\n".join(parts)
    SVG_PATH.write_text(svg, encoding="utf-8")
    cairosvg.svg2png(bytestring=svg.encode("utf-8"), write_to=str(PNG_PATH), output_width=1500, output_height=780)
    print(f"Wrote {SVG_PATH} and {PNG_PATH}: {two_way_count} two-way edges")


if __name__ == "__main__":
    main()
