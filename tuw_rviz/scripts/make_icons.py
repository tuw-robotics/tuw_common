#!/usr/bin/env python3
"""Draws the class icons of tuw_rviz (object displays, ShapeArray, Graph) on the TU Wien logo, needs python3-pil.

Each icon is drawn at 64x64 and scaled down to 16x16.

  python3 scripts/make_icons.py icons/classes        # writes the icons and preview.png (8x, light and dark)
"""
import sys
import os

from PIL import Image, ImageDraw, ImageFilter

N = 64
BLUE = (0, 102, 153, 255)        # TU blue, front face
BLUE_TOP = (64, 160, 210, 255)   # top face
BLUE_SIDE = (0, 70, 110, 255)    # side face
COV = (200, 0, 200, 255)         # covariance (magenta as in rviz PoseWithCovariance)
FOV = (255, 200, 0, 150)         # field of view
SENSOR = (60, 60, 60, 255)
RED, GREEN, AXBLUE = (230, 0, 0, 255), (0, 200, 0, 255), (0, 0, 230, 255)


def cube(d, cx, cy, s):
    """Isometric cube centred at cx, cy with edge length s."""
    h = s / 2
    o = s * 0.4  # depth offset
    front = [(cx - h, cy - h + o / 2), (cx + h - o / 2, cy - h + o / 2), (cx + h - o / 2, cy + h + o / 2),
             (cx - h, cy + h + o / 2)]
    top = [(cx - h, cy - h + o / 2), (cx - h + o / 2, cy - h), (cx + h, cy - h), (cx + h - o / 2, cy - h + o / 2)]
    side = [(cx + h - o / 2, cy - h + o / 2), (cx + h, cy - h), (cx + h, cy + h), (cx + h - o / 2, cy + h + o / 2)]
    d.polygon(front, fill=BLUE)
    d.polygon(top, fill=BLUE_TOP)
    d.polygon(side, fill=BLUE_SIDE)


def axes(d, x, y, length, w):
    d.line([(x, y), (x + length, y)], fill=RED, width=w)
    d.line([(x, y), (x, y - length)], fill=GREEN, width=w)
    d.line([(x, y), (x - length * 0.6, y + length * 0.6)], fill=AXBLUE, width=w)


def ellipse(d, cx, cy, rx, ry, w):
    d.ellipse([cx - rx, cy - ry, cx + rx, cy + ry], outline=COV, width=w)


def new():
    im = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    return im, ImageDraw.Draw(im)


def object_stamped():
    im, d = new()
    cube(d, 36, 30, 34)
    axes(d, 12, 52, 22, 6)
    return im


def object_with_covariance_stamped():
    im, d = new()
    ellipse(d, 32, 32, 30, 22, 6)
    cube(d, 32, 31, 28)
    return im


def object_with_covariance_array():
    im, d = new()
    for cx, cy in [(17, 17), (47, 27), (22, 48)]:
        ellipse(d, cx, cy, 15, 11, 5)
        cube(d, cx, cy - 1, 14)
    return im


def object_detection():
    im, d = new()
    d.polygon([(10, 54), (63, 6), (63, 63), (10, 63)], fill=FOV)  # field of view
    d.line([(10, 54), (63, 6)], fill=(230, 150, 0, 255), width=4)
    cube(d, 38, 42, 20)
    cube(d, 52, 24, 14)
    d.rectangle([0, 42, 20, 63], fill=SENSOR)  # sensor
    d.ellipse([4, 47, 16, 59], fill=(150, 200, 255, 255))  # lens
    return im


def shape_array():
    im, d = new()
    d.polygon([(6, 40), (20, 6), (46, 14), (38, 40)], outline=(255, 140, 0, 255), width=7)
    d.ellipse([30, 30, 61, 61], outline=(255, 220, 0, 255), width=7)
    d.line([(3, 60), (28, 48)], fill=(255, 140, 0, 255), width=7)
    return im


def graph():
    im, d = new()
    nodes = [(12, 14), (52, 18), (20, 52), (50, 50)]
    edges = [(0, 1), (0, 2), (1, 3), (2, 3), (0, 3)]
    for a, b in edges:
        d.line([nodes[a], nodes[b]], fill=(255, 140, 0, 255), width=5)
    for x, y in nodes:
        d.ellipse([x - 10, y - 10, x + 10, y + 10], fill=(255, 255, 255, 255))  # white ring
        d.ellipse([x - 6, y - 6, x + 6, y + 6], fill=(220, 0, 0, 255))
    return im


def halo(big, px=4):
    """White outline of px pixels (at 64x64) around the symbol, so that it stands out on the TU logo."""
    a = big.getchannel('A').point(lambda v: 255 if v > 60 else 0).filter(ImageFilter.MaxFilter(2 * px + 1))
    h = Image.new('RGBA', big.size, (255, 255, 255, 0))
    h.putalpha(a)
    h.alpha_composite(big)
    return h


# name: (drawing function, white outline)
icons = {
    'ObjectStamped': (object_stamped, True),
    'ObjectWithCovarianceStamped': (object_with_covariance_stamped, True),
    'ObjectWithCovarianceArray': (object_with_covariance_array, True),
    'ObjectDetection': (object_detection, True),
    'ShapeArray': (shape_array, False),
    'Graph': (graph, False),
}
out = sys.argv[1]
# background: the TU Wien logo tuw.png (16x16) next to this script in ../icons/classes
logo = Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'icons', 'classes', 'tuw.png')).convert('RGBA')
preview = Image.new('RGBA', (len(icons) * 140, 300), (255, 255, 255, 255))
for i, (name, (f, outline)) in enumerate(icons.items()):
    big = halo(f()) if outline else f()
    small = logo.copy()
    small.alpha_composite(big.resize((16, 16), Image.LANCZOS))
    small.save(f'{out}/{name}.png')
    preview.alpha_composite(small.resize((128, 128), Image.NEAREST), (i * 140 + 6, 6))
    dark = Image.new('RGBA', (16, 16), (48, 48, 48, 255))
    dark.alpha_composite(small)
    preview.alpha_composite(dark.resize((128, 128), Image.NEAREST), (i * 140 + 6, 146))
preview.save('preview.png')  # in the current folder, not installed
