"""CraftTogether - modular building kit batch (Song-style plain timber/plaster modules, 1-2 m grid).

Run:  blender.exe --background --factory-startup --python build_building.py
"""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import bmesh
from craft_lib import (PALETTE, add_cone, add_cube, finalize, reset_scene, write_manifest)


def build_floor_tile():
    reset_scene()
    bm = bmesh.new()
    # 2 m x 2 m stone slab, 12 cm thick, top at z = 0.12
    add_cube(bm, (0.0, 0.0, 0.06), (0.0, 0.0, 0.0), (2.0, 2.0, 0.12), 0)
    finalize(bm, "SM_Floor_Tile_01", "Building", [("M_Craft_Paving", PALETTE["rock"])])


def build_wall_plain():
    reset_scene()
    bm = bmesh.new()
    # 2 m wide (X) x 0.2 m thick (Y) x 2.5 m high plaster wall, timber base beam
    add_cube(bm, (0.0, 0.0, 1.25), (0.0, 0.0, 0.0), (2.0, 0.2, 2.5), 0)
    add_cube(bm, (0.0, 0.0, 0.12), (0.0, 0.0, 0.0), (2.04, 0.24, 0.24), 1)
    add_cube(bm, (0.0, 0.0, 2.40), (0.0, 0.0, 0.0), (2.04, 0.24, 0.20), 1)
    finalize(bm, "SM_Wall_Plain_01", "Building", [("M_Craft_Plaster", PALETTE["paper"]), ("M_Craft_Wood", PALETTE["wood"])])


def build_wall_window():
    reset_scene()
    bm = bmesh.new()
    # Same 2 x 2.5 m footprint; window opening 1.2 wide x 1.0 high in the middle.
    add_cube(bm, (0.0, 0.0, 0.45), (0.0, 0.0, 0.0), (2.0, 0.2, 0.90), 0)   # sill wall
    add_cube(bm, (0.0, 0.0, 2.20), (0.0, 0.0, 0.0), (2.0, 0.2, 0.60), 0)   # lintel wall
    add_cube(bm, (-0.80, 0.0, 1.40), (0.0, 0.0, 0.0), (0.40, 0.2, 1.00), 0)  # left pier
    add_cube(bm, (0.80, 0.0, 1.40), (0.0, 0.0, 0.0), (0.40, 0.2, 1.00), 0)   # right pier
    # Timber frame around the opening
    add_cube(bm, (0.0, 0.0, 0.93), (0.0, 0.0, 0.0), (1.32, 0.24, 0.07), 1)
    add_cube(bm, (0.0, 0.0, 1.87), (0.0, 0.0, 0.0), (1.32, 0.24, 0.07), 1)
    add_cube(bm, (-0.62, 0.0, 1.40), (0.0, 0.0, 0.0), (0.07, 0.24, 1.00), 1)
    add_cube(bm, (0.62, 0.0, 1.40), (0.0, 0.0, 0.0), (0.07, 0.24, 1.00), 1)
    add_cube(bm, (0.0, 0.0, 1.40), (0.0, 0.0, 0.0), (0.05, 0.07, 1.00), 1)
    finalize(bm, "SM_Wall_Window_01", "Building", [("M_Craft_Plaster", PALETTE["paper"]), ("M_Craft_Wood", PALETTE["wood"])])


def build_pillar():
    reset_scene()
    bm = bmesh.new()
    # 0.24 m timber post on a stone plinth, 2.5 m high
    add_cube(bm, (0.0, 0.0, 0.09), (0.0, 0.0, 0.0), (0.40, 0.40, 0.18), 1)
    add_cube(bm, (0.0, 0.0, 1.34), (0.0, 0.0, 0.0), (0.24, 0.24, 2.32), 0)
    add_cube(bm, (0.0, 0.0, 2.42), (0.0, 0.0, 0.0), (0.34, 0.34, 0.12), 0)
    finalize(bm, "SM_Pillar_Wood_01", "Building", [("M_Craft_Wood", PALETTE["wood"]), ("M_Craft_Paving", PALETTE["rock"])])


def build_roof_tile():
    reset_scene()
    bm = bmesh.new()
    tilt = -0.38
    # 2.2 m x 1.4 m roof plane with five raised tile ribs (both share the same pitch)
    add_cube(bm, (0.0, 0.0, 0.06), (tilt, 0.0, 0.0), (2.2, 1.4, 0.09), 0)
    for i in range(5):
        x = -0.88 + i * 0.44
        add_cube(bm, (x, 0.0, 0.115), (tilt, 0.0, 0.0), (0.09, 1.42, 0.06), 0)
    finalize(bm, "SM_Roof_Tile_01", "Building", [("M_Craft_RoofTile", PALETTE["rooftile"])])


def build_roof_ridge():
    reset_scene()
    bm = bmesh.new()
    add_cube(bm, (0.0, 0.0, 0.10), (0.0, 0.0, 0.0), (2.2, 0.26, 0.20), 0)
    add_cube(bm, (-1.06, 0.0, 0.20), (0.0, -0.55, 0.0), (0.34, 0.22, 0.16), 0)
    add_cube(bm, (1.06, 0.0, 0.20), (0.0, 0.55, 0.0), (0.34, 0.22, 0.16), 0)
    finalize(bm, "SM_Roof_Ridge_01", "Building", [("M_Craft_RoofTile", PALETTE["rooftile"])])


def build_stove():
    reset_scene()
    bm = bmesh.new()
    # Stone body, iron belly band, ink mouth, short chimney
    add_cone(bm, (0.0, 0.0, 0.55), (0.0, 0.0, 0.0), 0.55, 0.46, 0.85, segments=8, mat_index=0)
    add_cone(bm, (0.0, 0.0, 0.42), (0.0, 0.0, 0.0), 0.60, 0.60, 0.10, segments=8, mat_index=1)
    add_cube(bm, (0.0, -0.46, 0.36), (0.0, 0.0, 0.0), (0.34, 0.14, 0.26), 2)
    add_cone(bm, (0.0, 0.0, 1.20), (0.0, 0.0, 0.0), 0.16, 0.13, 0.50, segments=6, mat_index=1)
    finalize(bm, "SM_Stove_Furnace_01", "Building", [("M_Craft_Rock", PALETTE["rock"]), ("M_Craft_Iron", PALETTE["iron"]), ("M_Craft_Ink", PALETTE["ink"])])


def build_workbench():
    reset_scene()
    bm = bmesh.new()
    add_cube(bm, (0.0, 0.0, 0.86), (0.0, 0.0, 0.0), (1.6, 0.8, 0.08), 0)
    for x in (-0.70, 0.70):
        for y in (-0.32, 0.32):
            add_cube(bm, (x, y, 0.41), (0.0, 0.0, 0.0), (0.10, 0.10, 0.82), 1)
    add_cube(bm, (0.0, 0.0, 0.28), (0.0, 0.0, 0.0), (1.40, 0.60, 0.05), 1)
    finalize(bm, "SM_Workbench_01", "Building", [("M_Craft_Wood", PALETTE["wood"]), ("M_Craft_Bark", PALETTE["bark"])])


def build_fence():
    reset_scene()
    bm = bmesh.new()
    for x in (-0.95, 0.0, 0.95):
        add_cube(bm, (x, 0.0, 0.55), (0.0, 0.0, 0.0), (0.10, 0.10, 1.10), 0)
    add_cube(bm, (0.0, 0.0, 0.84), (0.0, 0.0, 0.0), (2.0, 0.06, 0.10), 0)
    add_cube(bm, (0.0, 0.0, 0.46), (0.0, 0.0, 0.0), (2.0, 0.06, 0.10), 0)
    finalize(bm, "SM_Fence_01", "Building", [("M_Craft_Wood", PALETTE["wood"])])


def build_chest():
    reset_scene()
    bm = bmesh.new()
    add_cube(bm, (0.0, 0.0, 0.21), (0.0, 0.0, 0.0), (0.80, 0.50, 0.42), 0)
    add_cube(bm, (0.0, 0.0, 0.46), (0.0, 0.0, 0.0), (0.84, 0.54, 0.08), 0)
    for x in (-0.24, 0.24):
        add_cube(bm, (x, 0.0, 0.46), (0.0, 0.0, 0.0), (0.06, 0.56, 0.09), 1)
    add_cube(bm, (0.0, -0.29, 0.40), (0.0, 0.0, 0.0), (0.12, 0.05, 0.14), 1)
    finalize(bm, "SM_Chest_01", "Building", [("M_Craft_Wood", PALETTE["wood"]), ("M_Craft_Iron", PALETTE["iron"])])


def main():
    build_floor_tile()
    build_wall_plain()
    build_wall_window()
    build_pillar()
    build_roof_tile()
    build_roof_ridge()
    build_stove()
    build_workbench()
    build_fence()
    build_chest()
    write_manifest("building")
    print("DONE building batch")


if __name__ == "__main__":
    main()
