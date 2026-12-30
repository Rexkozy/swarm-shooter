#!/usr/bin/env python3
"""Draws the game's own pixel art. Usage: make_sprites.py assets/sprites

Every sprite is white on transparent; the game tints it when drawing.
Needs only the Python standard library.
"""
import os
import struct
import sys
import zlib

SPRITES = {
    "low_0": """
...####...
.########.
##########
##.####.##
##########
.########.
...####...
""",
    "low_1": """
...####...
.########.
##########
###.##.###
##########
.########.
..##..##..
""",
    "mid_0": """
#........#
##......##
####..####
##########
.########.
...####...
....##....
""",
    "mid_1": """
..........
.#......#.
.###..###.
##########
.########.
...####...
....##....
""",
    "top_0": """
....##....
...####...
.########.
###.##.###
.########.
...####...
....##....
""",
    "top_1": """
....##....
#..####..#
.########.
###.##.###
.########.
#..####..#
....##....
""",
    "explosion": """
#...#....#
.#..#..#..
...#.#....
##.....###
...#.#....
.#..#..#..
#...#....#
""",
    "player": """
.....##.....
.....##.....
....####....
.##.####.##.
.##########.
############
############
###..##..###
""",
    "bonus": """
....####....
..########..
###.####.###
..########..
....####....
""",
}

ARROW_LEFT = ["..#..", ".##..", "#####", ".##..", "..#.."]


def rotate(glyph):
    """Quarter turn clockwise."""
    size = len(glyph)
    return ["".join(glyph[size - 1 - r][c] for r in range(size)) for c in range(size)]


def key_cap(width, glyph=None):
    """An 11 px tall key outline with an optional 5x5 glyph inside."""
    height = 11
    rows = [["."] * width for _ in range(height)]
    for x in range(1, width - 1):
        rows[0][x] = rows[height - 1][x] = "#"
    for y in range(1, height - 1):
        rows[y][0] = rows[y][width - 1] = "#"
    if glyph is None:  # space bar: a short line
        for x in range(8, width - 8):
            rows[6][x] = "#"
    else:
        for r, line in enumerate(glyph):
            for c, cell in enumerate(line):
                rows[3 + r][(width - 5) // 2 + c] = cell
    return "\n".join("".join(row) for row in rows)


up = rotate(ARROW_LEFT)
right = rotate(up)
down = rotate(right)
SPRITES["key_left"] = key_cap(11, ARROW_LEFT)
SPRITES["key_up"] = key_cap(11, up)
SPRITES["key_right"] = key_cap(11, right)
SPRITES["key_down"] = key_cap(11, down)
SPRITES["key_space"] = key_cap(31)


def chunk(kind, data):
    body = kind + data
    return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body))


def write_png(path, art):
    rows = art.strip().splitlines()
    width = len(rows[0])
    assert all(len(row) == width for row in rows), path
    raw = b""
    for row in rows:
        raw += b"\x00"  # filter type: none
        for cell in row:
            raw += b"\xff\xff\xff\xff" if cell == "#" else b"\xff\xff\xff\x00"
    header = struct.pack(">IIBBBBB", width, len(rows), 8, 6, 0, 0, 0)  # 8-bit RGBA
    with open(path, "wb") as out:
        out.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) +
                  chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else "assets/sprites"
    os.makedirs(folder, exist_ok=True)
    for name, art in SPRITES.items():
        write_png(os.path.join(folder, name + ".png"), art)
    print(f"wrote {len(SPRITES)} sprites to {folder}")


if __name__ == "__main__":
    main()
