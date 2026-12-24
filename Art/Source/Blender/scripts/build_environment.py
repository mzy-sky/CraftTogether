"""CraftTogether - environment kit batch (trees, bamboo, bushes, rocks, grass, stumps, mushrooms).

Run:  blender.exe --background --factory-startup --python build_environment.py
"""

import math
import os
import random
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import bmesh
from craft_lib import (PALETTE, add_blade, add_cone, add_ico, add_rock, finalize,
                       reset_scene, write_manifest)


def build_pine():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 1.1), (0.0, 0.0, 0.0), 0.14, 0.10, 2.2, segments=6, mat_index=0)
    tiers = [(2.0, 1.15, 1.35), (2.85, 0.92, 1.25), (3.75, 0.64, 1.15)]
    for base_z, radius, height in tiers:
        add_cone(bm, (0.0, 0.0, base_z + height * 0.5), (0.0, 0.0, 0.0), radius, 0.0, height, segments=7, mat_index=1)
    finalize(bm, "SM_Tree_Pine_01", "Environment", [("M_Craft_Bark", PALETTE["bark"]), ("M_Craft_Pine", PALETTE["pine"])])


def build_broadleaf():
    reset_scene()
    rng = random.Random(12)
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 1.2), (0.0, 0.0, 0.0), 0.20, 0.13, 2.4, segments=6, mat_index=0)
    blobs = [((0.05, 0.02, 2.85), 0.98), ((-0.58, 0.24, 2.50), 0.62), ((0.56, -0.22, 2.55), 0.58), ((0.10, 0.36, 3.20), 0.52)]
    for loc, radius in blobs:
        add_rock(bm, loc, radius, 1, 1, rng, jitter=0.16, flatten_z=None)
    finalize(bm, "SM_Tree_Broadleaf_01", "Environment", [("M_Craft_Bark", PALETTE["bark"]), ("M_Craft_Leaf", PALETTE["herb"])])


def build_bamboo():
    reset_scene()
    rng = random.Random(13)
    bm = bmesh.new()
    stalks = [(0.0, 0.0, 3.8, 0.0), (0.22, 0.12, 3.2, -0.06), (-0.20, 0.16, 3.0, 0.05), (0.05, -0.24, 2.7, 0.04), (-0.12, -0.10, 2.4, -0.05)]
    for x, y, height, tilt in stalks:
        add_cone(bm, (x, y, height * 0.5), (tilt, tilt * 0.5, 0.0), 0.045, 0.030, height, segments=5, mat_index=0)
        for k in range(3):
            ang = rng.uniform(0.0, math.tau)
            z = height - 0.15 - k * 0.35
            loc = (x + math.cos(ang) * 0.26, y + math.sin(ang) * 0.26, z)
            add_cone(bm, loc, (0.0, 1.15, ang), 0.080, 0.0, 0.44, segments=4, mat_index=0, scale=(1.0, 0.22, 1.0))
    finalize(bm, "SM_Bamboo_Cluster_01", "Environment", [("M_Craft_Bamboo", PALETTE["bamboo"])])


def build_bush():
    reset_scene()
    rng = random.Random(14)
    bm = bmesh.new()
    for loc, radius in [((0.0, 0.0, 0.30), 0.42), ((0.34, 0.10, 0.22), 0.28), ((-0.28, 0.14, 0.22), 0.26)]:
        add_rock(bm, loc, radius, 1, 0, rng, jitter=0.18, flatten_z=0.0)
    finalize(bm, "SM_Bush_01", "Environment", [("M_Craft_Leaf", PALETTE["herb"])])


def build_grass_tuft():
    reset_scene()
    rng = random.Random(15)
    bm = bmesh.new()
    for i in range(9):
        ang = (i / 9.0) * math.tau + rng.uniform(-0.3, 0.3)
        add_blade(bm, ang, rng.uniform(0.02, 0.05), rng.uniform(0.12, 0.30), rng.uniform(0.20, 0.34), rng.uniform(0.020, 0.032), segs=2, mat_index=0)
    finalize(bm, "SM_Grass_Tuft_01", "Environment", [("M_Craft_Grass", PALETTE["herb"])])


def build_boulder():
    reset_scene()
    rng = random.Random(16)
    bm = bmesh.new()
    add_rock(bm, (0.0, 0.0, 0.42), 0.72, 2, 0, rng, jitter=0.24, squash=(1.10, 0.90, 0.86), flatten_z=0.0)
    finalize(bm, "SM_Rock_Boulder_01", "Environment", [("M_Craft_Rock", PALETTE["rock"])])


def build_flat_rock():
    reset_scene()
    rng = random.Random(17)
    bm = bmesh.new()
    add_rock(bm, (0.0, 0.0, 0.08), 0.55, 2, 0, rng, jitter=0.20, squash=(1.35, 1.05, 0.30), flatten_z=0.0)
    finalize(bm, "SM_Rock_Flat_01", "Environment", [("M_Craft_Rock", PALETTE["rock"])])


def build_stump():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 0.22), (0.0, 0.0, 0.0), 0.29, 0.24, 0.44, segments=8, mat_index=0)
    add_cone(bm, (0.0, 0.0, 0.45), (0.0, 0.0, 0.0), 0.235, 0.225, 0.03, segments=8, mat_index=1)
    finalize(bm, "SM_Stump_01", "Environment", [("M_Craft_Bark", PALETTE["bark"]), ("M_Craft_Wood", PALETTE["wood"])])


def build_log():
    reset_scene()
    bm = bmesh.new()
    add_cone(bm, (0.0, 0.0, 0.17), (0.0, math.pi * 0.5, 0.0), 0.17, 0.15, 1.45, segments=7, mat_index=0)
    add_cone(bm, (0.30, 0.12, 0.30), (0.9, 0.0, 0.6), 0.055, 0.035, 0.42, segments=5, mat_index=0)
    add_cone(bm, (-0.25, -0.10, 0.28), (0.9, 0.0, -2.1), 0.050, 0.032, 0.34, segments=5, mat_index=0)
    finalize(bm, "SM_Log_01", "Environment", [("M_Craft_Bark", PALETTE["bark"])])


def build_mushroom():
    reset_scene()
    bm = bmesh.new()
    for loc, scale in [((0.0, 0.0, 0.0), 1.0), ((0.16, 0.08, 0.0), 0.72), ((-0.13, 0.06, 0.0), 0.58)]:
        x, y, z = loc
        add_cone(bm, (x, y, z + 0.09 * scale), (0.0, 0.0, 0.0), 0.045 * scale, 0.040 * scale, 0.18 * scale, segments=6, mat_index=0)
        add_cone(bm, (x, y, z + 0.20 * scale), (0.0, 0.0, 0.0), 0.15 * scale, 0.075 * scale, 0.095 * scale, segments=7, mat_index=1)
    finalize(bm, "SM_Mushroom_01", "Environment", [("M_Craft_Paper", PALETTE["paper"]), ("M_Craft_Rust", PALETTE["rust"])])


def main():
    build_pine()
    build_broadleaf()
    build_bamboo()
    build_bush()
    build_grass_tuft()
    build_boulder()
    build_flat_rock()
    build_stump()
    build_log()
    build_mushroom()
    write_manifest("environment")
    print("DONE environment batch")


if __name__ == "__main__":
    main()
