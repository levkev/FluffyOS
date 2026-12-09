import json

from palette import PALETTE_PATH, contrast


def main():
    palette = json.loads(PALETTE_PATH.read_text(encoding="utf-8"))
    backgrounds = {
        f"{group}.{role}": value
        for group in ("background", "surface")
        for role, value in palette[group].items()
    }
    checks = [
        (f"text.{role}", value, 4.5) for role, value in palette["text"].items()
    ]
    checks.append(("focus.ring", palette["focus"]["ring"], 3.0))
    passed = True
    for role, foreground, minimum in checks:
        ratio, background = min(
            (contrast(foreground, value), name) for name, value in backgrounds.items()
        )
        print(f"{role}: minimum {ratio:.2f}:1 on {background} (required {minimum:g}:1)")
        passed &= ratio >= minimum
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
