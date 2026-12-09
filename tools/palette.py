from pathlib import Path

PALETTE_PATH = Path(__file__).resolve().parents[1] / "config/theme/fluffy-neon-palette.json"


def linear_channel(channel):
    srgb = channel / 255
    if srgb <= 0.04045:
        return srgb / 12.92
    return ((srgb + 0.055) / 1.055) ** 2.4


def rgb(color):
    if len(color) != 7 or not color.startswith("#"):
        raise ValueError(f"Expected an RGB hex color, received {color!r}")
    return tuple(int(color[offset:offset + 2], 16) for offset in (1, 3, 5))


def luminance(color):
    red, green, blue = (linear_channel(channel) for channel in rgb(color))
    return 0.2126 * red + 0.7152 * green + 0.0722 * blue


def contrast(first, second):
    darker, lighter = sorted((luminance(first), luminance(second)))
    return (lighter + 0.05) / (darker + 0.05)
