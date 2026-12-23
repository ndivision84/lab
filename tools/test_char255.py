#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""CP437 character reference (0..255) for Labirint."""

CP437_0_31 = [
    " ", "☺", "☻", "♥", "♦", "♣", "♠", "•",
    "◘", "○", "◙", "♂", "♀", "♪", "♫", "☼",
    "►", "◄", "↕", "‼", "¶", "§", "▬", "↨",
    "↑", "↓", "→", "←", "∟", "↔", "▲", "▼"
]

def cp437_char(code: int) -> str:
    if 0 <= code <= 31:
        return CP437_0_31[code]
    if code == 127:
        return "⌂"
    if 32 <= code <= 126:
        return chr(code)
    return bytes([code]).decode("cp437")

def main() -> None:
    print("CP437 character reference (dec / hex / char)")
    print("=" * 72)
    for start in range(0, 256, 4):
        parts = []
        for code in range(start, min(start + 4, 256)):
            ch = cp437_char(code)
            parts.append(f"{code:3d} 0x{code:02X} {ch}")
        print("   ".join(parts))

if __name__ == "__main__":
    main()
