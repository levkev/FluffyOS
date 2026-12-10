import argparse
from configparser import ConfigParser
from pathlib import Path

from palette import contrast


def rgb_hex(value):
    return "#" + "".join(f"{int(channel):02x}" for channel in value.split(","))


def main():
    parser = argparse.ArgumentParser(description="Check contrast in a generated KDE colour scheme.")
    parser.add_argument("scheme", type=Path)
    parser.add_argument("--minimum-text", type=float, default=7.0)
    args = parser.parse_args()
    config = ConfigParser()
    with args.scheme.open(encoding="ascii") as source:
        config.read_file(source)

    failures = []
    for section in config.sections():
        if not section.startswith("Colors:"):
            continue
        colors = config[section]
        for role, value in colors.items():
            minimum = args.minimum_text if role.startswith("foreground") else 3.0
            if not role.startswith(("foreground", "decoration")):
                continue
            ratio = min(contrast(rgb_hex(value), rgb_hex(colors[key]))
                        for key in ("BackgroundNormal", "BackgroundAlternate"))
            if ratio < minimum:
                failures.append(f"{section} {role} is {ratio:.2f}:1, expected {minimum:g}:1")

    selected = rgb_hex(config["Colors:Selection"]["BackgroundNormal"])
    body = rgb_hex(config["Colors:View"]["BackgroundNormal"])
    if contrast(selected, body) < 3.0:
        failures.append("The selection background is too close to the view background.")

    for failure in failures:
        print(failure)
    return bool(failures)


if __name__ == "__main__":
    raise SystemExit(main())
