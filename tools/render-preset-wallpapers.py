import argparse
from math import exp
from pathlib import Path
from random import Random

from PIL import Image, ImageDraw, ImageFilter

W, H = 1920, 1080


def sky(top, bottom, highlights, seed):
    rng = Random(seed)
    image = Image.new('RGB', (W, H))
    pixels = []
    for y in range(H):
        fy = y / H
        base = [a + (b - a) * fy for a, b in zip(top, bottom)]
        for x in range(W):
            fx = x / W
            light = [0.0, 0.0, 0.0]
            for gx, gy, rx, ry, rgb in highlights:
                opacity = exp(-((fx - gx) / rx) ** 2 - ((fy - gy) / ry) ** 2)
                for channel in range(3):
                    light[channel] += opacity * rgb[channel]
            grain = rng.gauss(0, 0.65)
            pixels.append(tuple(max(0, min(255, round(base[i] + light[i] + grain))) for i in range(3)))
    image.putdata(pixels)
    return image


def glow(image, render, radius):
    layer = Image.new('RGBA', image.size)
    render(ImageDraw.Draw(layer))
    image.paste(layer.filter(ImageFilter.GaussianBlur(radius)), mask=layer.filter(ImageFilter.GaussianBlur(radius)).getchannel('A'))


def ridge(draw, vertices, fill):
    draw.polygon([*vertices, (W, H), (0, H)], fill=fill)


def stars(draw, seed, shades, count, lower_limit):
    rng = Random(seed)
    for _ in range(count):
        x, y = rng.randrange(W), rng.randrange(lower_limit)
        radius = rng.choices((1, 2, 3), (20, 4, 1))[0]
        draw.ellipse((x, y, x + radius, y + radius), fill=rng.choice(shades))


def cyber_ice():
    image = sky((7, 13, 38), (10, 23, 42), [(0.53, 0.52, .40, .30, (10, 52, 69)),
                                                    (.68, .26, .30, .23, (15, 14, 40))], 10)
    d = ImageDraw.Draw(image)
    stars(d, 31, [(32, 64, 91), (54, 90, 130), (73, 117, 150)], 140, 550)
    for y in range(265, 615, 34):
        d.line((0, y, W, y), fill=(17, 38 + (y - 265) // 16, 68), width=1)
    glow(image, lambda painter: painter.line((350, 610, 1440, 468), fill=(48, 211, 248, 120), width=30), 33)
    ridge(d, [(0, 690), (290, 549), (453, 591), (573, 494), (698, 617), (1000, 573),
              (1135, 517), (1350, 595), (1585, 513), (W, 672)], (13, 39, 66))
    crystals = [
        ((425, 824), (523, 565), (768, 410), (712, 683), (577, 836)),
        ((535, 889), (763, 594), (928, 216), (1007, 530), (855, 867)),
        ((761, 896), (994, 593), (1135, 321), (1224, 601), (1040, 883)),
        ((983, 918), (1203, 660), (1388, 436), (1426, 671), (1217, 878)),
        ((1122, 903), (1488, 720), (1564, 546), (1588, 757), (1474, 889)),
    ]
    for index, (base, shoulder, summit, spine, foot) in enumerate(crystals):
        d.polygon([base, shoulder, summit, spine, foot], fill=(15 + index * 2, 32, 66 + index * 3))
        d.polygon([shoulder, summit, spine], fill=(27 + index * 3, 91 - index * 7, 129 + index * 5))
        d.polygon([base, shoulder, spine, foot], fill=(21, 83 - index * 5, 105 + index * 6))
        d.polygon([shoulder, summit, (spine[0] - 45, spine[1] - 12)], fill=(58 - index * 3, 166 - index * 14, 188 - index * 8))
        d.line([base, shoulder, summit, spine], fill=(92 - index * 5, 218 - index * 21, 231 - index * 8), width=2)
        d.line([shoulder, spine, foot], fill=(38, 116 - index * 6, 162), width=2)
    ridge(d, [(0, 866), (384, 798), (730, 876), (1022, 842), (1286, 876), (1700, 800), (W, 826)], (9, 25, 45))
    ridge(d, [(0, 931), (389, 893), (851, 959), (1270, 896), (1580, 912), (W, 883)], (7, 16, 34))
    for points in [[(71, 1079), (430, 976), (740, 939), (990, 875)],
                   [(554, 1080), (690, 1014), (960, 974), (1095, 914)],
                   [(1292, 1055), (1450, 982), (1600, 956), (1920, 952)]]:
        d.line(points, fill=(23, 83, 109), width=2)
    return image


def sakura_night():
    image = sky((24, 14, 39), (37, 21, 47), [(.60, .46, .33, .26, (103, 41, 54)),
                                                 (.36, .55, .33, .18, (65, 21, 48))], 23)
    d = ImageDraw.Draw(image)
    stars(d, 75, [(109, 68, 117), (145, 92, 128), (176, 115, 132)], 90, 650)
    glow(image, lambda painter: painter.ellipse((975, 220, 1305, 550), fill=(251, 151, 124, 150)), 55)
    d.ellipse((1000, 242, 1280, 522), fill=(231, 145, 139))
    rng = Random(11)
    for y in range(345, 550, 11):
        shift = rng.randrange(0, 42)
        d.line((530 + shift, y, 1520 - shift, y), fill=(131, 71 + shift // 4, 111), width=rng.randrange(1, 4))
    ridge(d, [(0, 657), (262, 564), (412, 620), (654, 495), (865, 609), (1074, 533),
              (1250, 639), (1515, 521), (1715, 608), (W, 520)], (58, 30, 65))
    ridge(d, [(0, 718), (300, 663), (610, 703), (930, 617), (1070, 657), (1460, 616), (W, 669)], (46, 25, 56))
    for _ in range(160):
        y = rng.randrange(665, 950)
        x = int(rng.triangular(300, 1750, 1120))
        d.line((x, y, x + rng.randrange(10, 140), y), fill=rng.choice([(61, 32, 61), (90, 45, 72), (118, 53, 75)]), width=1)
    ridge(d, [(0, 856), (301, 859), (555, 816), (674, 782), (836, 795), (1016, 866), (1319, 899), (W, 872)], (31, 17, 34))
    # A seated fox on the ridge, drawn as layered silhouette shapes.
    tail = [(798, 793), (840, 795), (879, 776), (913, 747), (942, 716), (969, 710), (949, 734),
            (945, 770), (921, 804), (885, 822), (842, 825), (797, 818)]
    d.polygon(tail, fill=(45, 24, 47))
    d.polygon([(912, 750), (942, 716), (969, 710), (949, 734), (945, 765), (931, 778)], fill=(114, 61, 82))
    fox = [(730, 801), (768, 781), (775, 742), (775, 703), (784, 673), (775, 613), (805, 635),
           (825, 636), (853, 609), (846, 654), (858, 671), (886, 681), (870, 694), (837, 690),
           (820, 716), (815, 749), (832, 782), (842, 813), (789, 821), (747, 818)]
    d.polygon(fox, fill=(41, 22, 43))
    d.line(fox[4:15], fill=(172, 91, 113), width=2)
    d.polygon([(788, 652), (784, 628), (800, 645)], fill=(131, 64, 88))
    d.ellipse((843, 672, 848, 674), fill=(246, 164, 155))
    trees = [([(21, 676), (90, 440), (176, 239), (300, 102), (530, 28)], 25),
             ([(146, 320), (320, 254), (446, 170), (635, 105)], 12),
             ([(270, 128), (407, 128), (522, 190), (710, 184)], 9),
             ([(1920, 441), (1773, 243), (1650, 134), (1461, 64)], 22),
             ([(1773, 243), (1610, 249), (1500, 196), (1358, 162)], 9)]
    for path, width in trees:
        d.line(path, fill=(40, 21, 43), width=width, joint='curve')
        for x, y in path[1:]:
            for _ in range(24):
                cx, cy = rng.gauss(x, 49), rng.gauss(y, 25)
                size = rng.randrange(2, 10)
                d.ellipse((cx-size, cy-size/2, cx+size, cy+size/2), fill=rng.choice([
                    (91, 38, 75), (115, 47, 88), (150, 66, 106), (178, 82, 115), (206, 105, 137)]))
    for _ in range(45):
        x, y = rng.randrange(140, 1820), rng.randrange(138, 733)
        d.ellipse((x, y, x+4, y+2), fill=rng.choice([(182, 78, 112), (140, 54, 91)]))
    return image


def midnight():
    image = sky((7, 10, 15), (13, 16, 23), [(.58, .47, .38, .20, (18, 25, 31))], 10)
    d = ImageDraw.Draw(image)
    stars(d, 58, [(30, 38, 49), (41, 52, 63)], 55, 445)
    # Overlapping ridges in graphite, with sparse cool silver highlights.
    for index, (points, fill) in enumerate([
        ([(0, 681), (451, 613), (779, 624), (1058, 489), (1256, 578), (1566, 532), (W, 574)], (22, 29, 37)),
        ([(0, 729), (247, 702), (586, 780), (1024, 584), (1232, 692), (1514, 641), (W, 682)], (15, 22, 30)),
        ([(0, 870), (411, 782), (805, 829), (1126, 739), (1501, 821), (W, 734)], (12, 17, 24)),
        ([(0, 924), (359, 888), (625, 933), (995, 851), (1366, 908), (W, 813)], (8, 13, 20)),
    ]):
        ridge(d, points, fill)
        d.line(points, fill=(41 - index*4, 54 - index*5, 65 - index*5), width=2)
        for fraction in (.12, .26, .42, .62):
            path = [(x, y + (H - y) * fraction) for x, y in points]
            d.line(path, fill=tuple(channel + round(8 * (1 - fraction)) for channel in fill), width=1)
    d.line([(852, 586), (1058, 489), (1256, 578)], fill=(77, 93, 105), width=2)
    d.line((1058, 489, 1024, 584), fill=(38, 48, 59), width=1)
    for radius in [86, 106, 139]:
        d.arc((1058-radius, 425-radius, 1058+radius, 425+radius), 215, 322, fill=(49, 60, 72), width=1)
    return image


def main():
    parser = argparse.ArgumentParser(description="Render the original FluffyOS preset wallpapers.")
    parser.add_argument("output", type=Path)
    output = parser.parse_args().output
    output.mkdir(parents=True, exist_ok=True)
    artwork = {"cyber-ice": cyber_ice, "sakura-night": sakura_night, "midnight-stealth": midnight}
    for name, draw in artwork.items():
        draw().save(output / f"{name}.webp", quality=93, method=6)


if __name__ == "__main__":
    main()
