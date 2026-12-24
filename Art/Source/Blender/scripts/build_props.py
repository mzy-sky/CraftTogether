"""CraftTogether - props & tools batch (stone axe, pickaxe, talisman, pill bottle, campfire, stone lantern).

Run:  blender.exe --background --factory-startup --python build_props.py
"""

import math
import os
import random
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import bmesh
from craft_lib import (PALETTE, add_cone, add_cube, add_rock, finalize, reset_scene, write_manifest)


def build_axe():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.02, 0.0, 0.30), (0.0, 0.32, 0.0), 0.028, 0.032, 0.56, segments=6, mat_index=0)
    add_cube(bm, (0.13, 0.0, 0.545), (0.0, 0.32, 0.0), (0.22, 0.055, 0.15), 1)
    add_cube(bm, (0.235, 0.0, 0.585), (0.0, 0.32, 0.0), (0.07, 0.045, 0.17), 1)
    finalize(bm, "SM_Tool_Axe_01", "Props", [("M_Craft_Bark", PALETTE["bark"]), ("M_Craft_Rock", PALETTE["rock"])])


def build_pickaxe():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 0.30), (0.0, 0.0, 0.0), 0.026, 0.030, 0.56, segments=6, mat_index=0)
    add_cube(bm, (0.0, 0.0, 0.565), (0.0, 0.0, 0.0), (0.36, 0.055, 0.085), 1)
    add_cone(bm, (0.23, 0.0, 0.565), (0.0, math.pi * 0.5, 0.0), 0.045, 0.0, 0.15, segments=4, mat_index=1)
    add_cone(bm, (-0.23, 0.0, 0.565), (0.0, -math.pi * 0.5, 0.0), 0.045, 0.0, 0.15, segments=4, mat_index=1)
    finalize(bm, "SM_Tool_Pickaxe_01", "Props", [("M_Craft_Bark", PALETTE["bark"]), ("M_Craft_Rock", PALETTE["rock"])])


def build_talisman():
    reset_scene()
    bm = bmesh.new()
    add_cube(bm, (0.0, 0.0, 0.17), (0.0, 0.0, 0.0), (0.11, 0.007, 0.34), 0)
    add_cube(bm, (0.0, 0.0, 0.355), (0.0, 0.0, 0.0), (0.14, 0.03, 0.03), 1)
    add_cube(bm, (0.0, -0.006, 0.245), (0.0, 0.0, 0.0), (0.035, 0.008, 0.035), 2)
    finalize(bm, "SM_Charm_Talisman_01", "Props", [("M_Craft_Paper", PALETTE["paper"]), ("M_Craft_Wood", PALETTE["wood"]), ("M_Craft_Cinnabar", PALETTE["cinnabar"])])


def build_pill_bottle():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 0.10), (0.0, 0.0, 0.0), 0.090, 0.055, 0.20, segments=8, mat_index=0)
    add_cone(bm, (0.0, 0.0, 0.16), (0.0, 0.0, 0.0), 0.082, 0.080, 0.03, segments=8, mat_index=1)
    add_cone(bm, (0.0, 0.0, 0.235), (0.0, 0.0, 0.0), 0.036, 0.032, 0.07, segments=6, mat_index=0)
    add_cone(bm, (0.0, 0.0, 0.285), (0.0, 0.0, 0.0), 0.044, 0.030, 0.04, segments=6, mat_index=2)
    finalize(bm, "SM_Pill_Bottle_01", "Props", [("M_Craft_Porcelain", PALETTE["paper"]), ("M_Craft_Cinnabar", PALETTE["cinnabar"]), ("M_Craft_Wood", PALETTE["wood"])])


def build_campfire():
    reset_scene()
    rng = random.Random(31)
    bm = bmesh.new()
    for i in range(6):
        ang = (i / 6.0) * math.tau
        x = math.cos(ang) * 0.46
        y = math.sin(ang) * 0.46
        add_rock(bm, (x, y, 0.10), rng.uniform(0.10, 0.13), 1, 0, rng, jitter=0.15, flatten_z=0.0)
    for rot in [(0.55, 0.0, 0.3), (-0.5, 0.0, 1.4), (0.1, 0.55, 2.4)]:
        add_cone(bm, (0.0, 0.0, 0.14), rot, 0.05, 0.035, 0.52, segments=6, mat_index=1)
    finalize(bm, "SM_Campfire_01", "Props", [("M_Craft_Rock", PALETTE["rock"]), ("M_Craft_Bark", PALETTE["bark"])])


def build_lantern():
    reset_scene()
    bm = bmesh.new()
    add_cube(bm, (0.0, 0.0, 0.06), (0.0, 0.0, 0.0), (0.44, 0.44, 0.12), 0)
    add_cube(bm, (0.0, 0.0, 0.38), (0.0, 0.0, 0.0), (0.18, 0.18, 0.52), 0)
    add_cube(bm, (0.0, 0.0, 0.82), (0.0, 0.0, 0.0), (0.30, 0.30, 0.26), 1)
    add_cube(bm, (0.0, 0.0, 1.00), (0.0, 0.0, 0.0), (0.52, 0.52, 0.10), 0)
    add_cube(bm, (0.0, 0.0, 1.10), (0.0, 0.0, 0.0), (0.18, 0.18, 0.10), 0)
    finalize(bm, "SM_Stone_Lantern_01", "Props", [("M_Craft_Rock", PALETTE["rock"]), ("M_Craft_Paper", PALETTE["paper"])])


def main():
    build_axe()
    build_pickaxe()
    build_talisman()
    build_pill_bottle()
    build_campfire()
    build_lantern()
    write_manifest("props")
    print("DONE props batch")


if __name__ == "__main__":
    main()
