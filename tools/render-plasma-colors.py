import argparse
import json
from pathlib import Path

from palette import PALETTE_PATH, contrast, rgb


def readable(background, alternate, *preferred, minimum):
    for candidate in preferred:
        if min(contrast(background, candidate), contrast(alternate, candidate)) >= minimum:
            return candidate
    return max(("#FFFFFF", "#000000"), key=lambda color: min(contrast(background, color), contrast(alternate, color)))


def color_group(palette, background, alternate, selected=False):
    text = palette["text"]
    accent = palette["accent"]
    status = palette["status"]
    foregrounds = {
        "ForegroundNormal": text["primary"],
        "ForegroundInactive": text["muted"],
        "ForegroundActive": accent["tertiary"],
        "ForegroundLink": accent["tertiary"],
        "ForegroundVisited": accent["secondary"],
        "ForegroundNegative": status["error"],
        "ForegroundNeutral": status["warning"],
        "ForegroundPositive": status["success"],
    }
    fallback = palette["background"]["deep"] if selected else text["primary"]
    focus = fallback if selected else palette["focus"]["ring"]
    return {
        "BackgroundNormal": background,
        "BackgroundAlternate": alternate,
        "DecorationFocus": focus,
        "DecorationHover": focus,
        **{
            role: readable(background, alternate, color, fallback, minimum=palette.get("minimumTextContrast", 4.5))
            for role, color in foregrounds.items()
        },
    }


def render(palette, scheme="FluffyNeon", name="Fluffy Neon"):
    background = palette["background"]
    surface = palette["surface"]
    accent = palette["accent"]
    groups = {
        "Button": color_group(palette, surface["raised"], surface["base"]),
        "Complementary": color_group(palette, surface["base"], surface["raised"]),
        "Header": color_group(palette, surface["base"], surface["raised"]),
        "Selection": color_group(palette, accent["primary"], accent["primary"], selected=True),
        "Tooltip": color_group(palette, surface["opaque"], surface["raised"]),
        "View": color_group(palette, background["deep"], background["base"]),
        "Window": color_group(palette, background["base"], surface["base"]),
    }
    lines = ["[General]", f"ColorScheme={scheme}", f"Name={name}", ""]
    for section, values in groups.items():
        lines.append(f"[Colors:{section}]")
        for role, value in values.items():
            lines.append(f"{role}={','.join(map(str, rgb(value)))}")
        lines.append("")
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description="Render the Fluffy Neon palette for KDE.")
    parser.add_argument("--palette", type=Path, default=PALETTE_PATH)
    parser.add_argument("--scheme", default="FluffyNeon")
    parser.add_argument("--name", default="Fluffy Neon")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    palette = json.loads(args.palette.read_text(encoding="utf-8"))
    colors = render(palette, args.scheme, args.name)
    if args.output:
        args.output.write_text(colors, encoding="ascii")
    else:
        print(colors, end="")


if __name__ == "__main__":
    main()
