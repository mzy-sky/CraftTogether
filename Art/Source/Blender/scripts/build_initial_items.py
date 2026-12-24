"""CraftTogether - initial item asset batch.

Procedural, original low-poly props in the Song-dynasty plain style (single material per asset,
flat shading, 0.5-1 m scale, origin at ground centre).

Run:
  blender.exe --background --factory-startup --python build_initial_items.py
Outputs:
  Art/Source/Blender/Items/<Name>.blend
  Art/Export/Items/<Name>.fbx
"""

import bpy
import bmesh
import math
import os
import random
from mathutils import Euler, Matrix, Vector

ROOT = r"D:\DevFolder\UE5\Game\craft_together"
SRC_DIR = os.path.join(ROOT, "Art", "Source", "Blender", "Items")
EXP_DIR = os.path.join(ROOT, "Art", "Export", "Items")

# Low-saturation Song palette shared with docs/art/style-guide.md (RGB 0..1, sRGB-ish).
PALETTE = {
    "ink": (0.18, 0.17, 0.15),
    "ochre": (0.72, 0.61, 0.45),
    "indigo": (0.50, 0.60, 0.62),
    "silk": (0.95, 0.93, 0.87),
    "cinnabar": (0.70, 0.23, 0.18),
    "stoneblue": (0.25, 0.43, 0.56),
    "bark": (0.42, 0.34, 0.26),
    "rock": (0.49, 0.52, 0.53),
    "iron": (0.36, 0.38, 0.40),
    "rust": (0.58, 0.35, 0.26),
    "herb": (0.47, 0.55, 0.33),
    "wood": (0.78, 0.66, 0.50),
}


def reset_scene():
    bpy.ops.wm.read_factory_settings(use_empty=True)


def make_material(name, rgb):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    if bsdf is not None:
        bsdf.inputs["Base Color"].default_value = (rgb[0], rgb[1], rgb[2], 1.0)
        bsdf.inputs["Roughness"].default_value = 0.9
    return mat


def transform(loc, euler_rot=(0.0, 0.0, 0.0), scale=(1.0, 1.0, 1.0)):
    return (
        Matrix.Translation(Vector(loc))
        @ Euler(euler_rot, "XYZ").to_matrix().to_4x4()
        @ Matrix.Diagonal((scale[0], scale[1], scale[2], 1.0))
    )


def add_cone(bm, loc, rot, r1, r2, depth, segments=6, mat_index=0):
    res = bmesh.ops.create_cone(
        bm, cap_ends=True, cap_tris=True, segments=segments,
        radius1=r1, radius2=r2, depth=depth, matrix=transform(loc, rot),
    )
    for v in res["verts"]:
        for f in v.link_faces:
            f.material_index = mat_index


def add_cube(bm, loc, rot, scale, mat_index=0):
    res = bmesh.ops.create_cube(bm, size=1.0, matrix=transform(loc, rot, scale))
    for v in res["verts"]:
        for f in v.link_faces:
            f.material_index = mat_index


def add_rock(bm, loc, radius, subdiv, mat_index, rng, jitter=0.22, squash=(1.0, 1.0, 1.0), flatten_z=0.0):
    res = bmesh.ops.create_icosphere(bm, subdivisions=subdiv, radius=radius, matrix=Matrix.Translation(Vector(loc)))
    center = Vector(loc)
    for v in res["verts"]:
        d = (v.co - center) * (1.0 + rng.uniform(-jitter, jitter))
        d.x *= squash[0]
        d.y *= squash[1]
        d.z *= squash[2]
        p = center + d
        if flatten_z is not None and p.z < flatten_z:
            p.z = flatten_z
        v.co = p
    for v in res["verts"]:
        for f in v.link_faces:
            f.material_index = mat_index


def finalize(bm, name, material_colors):
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    me.validate()

    mat_names = []
    for mname, rgb in material_colors:
        mat = make_material(mname, rgb)
        me.materials.append(mat)
        mat_names.append(mname)

    obj = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(obj)

    tris = sum(max(0, len(p.vertices) - 2) for p in me.polygons)
    print("ASSET %s tris=%d verts=%d mats=%s" % (name, tris, len(me.vertices), ",".join(mat_names)))

    blend_path = os.path.join(SRC_DIR, name + ".blend")
    fbx_path = os.path.join(EXP_DIR, name + ".fbx")
    bpy.ops.wm.save_as_mainfile(filepath=blend_path)

    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.export_scene.fbx(
        filepath=fbx_path,
        use_selection=True,
        object_types={"MESH"},
        global_scale=1.0,
        apply_unit_scale=True,
        apply_scale_options="FBX_SCALE_ALL",
        axis_forward="-Z",
        axis_up="Y",
        mesh_smooth_type="FACE",
        use_tspace=False,
        bake_anim=False,
        add_leaf_bones=False,
    )
    return obj


def build_branch_pile():
    reset_scene()
    rng = random.Random(101)
    bm = bmesh.new()
    # Five tapered branches stacked loosely (crossed, low poly, 6-sided).
    specs = [
        ((0.00, 0.00, 0.045), (0.00, 0.10, 0.10), 0.050, 0.032, 0.78),
        ((0.02, 0.06, 0.115), (0.00, -0.08, -0.06), 0.044, 0.028, 0.70),
        ((-0.04, -0.03, 0.050), (0.05, 0.00, 0.55), 0.040, 0.026, 0.62),
        ((0.05, -0.05, 0.170), (0.03, 0.06, -0.32), 0.036, 0.022, 0.58),
        ((-0.02, 0.08, 0.150), (-0.04, -0.05, 0.30), 0.032, 0.020, 0.52),
    ]
    for loc, rot, r1, r2, depth in specs:
        add_cone(bm, loc, rot, r1, r2, depth, segments=6, mat_index=0)
    finalize(bm, "SM_BranchPile_01", [("M_Craft_Bark", PALETTE["bark"])])


def build_stone():
    reset_scene()
    rng = random.Random(202)
    bm = bmesh.new()
    add_rock(bm, (0.0, 0.0, 0.21), 0.34, 2, 0, rng, jitter=0.20, squash=(1.05, 0.86, 0.68), flatten_z=0.0)
    finalize(bm, "SM_Stone_01", [("M_Craft_Rock", PALETTE["rock"])])


def build_iron_ore():
    reset_scene()
    rng = random.Random(303)
    bm = bmesh.new()
    add_rock(bm, (0.0, 0.0, 0.20), 0.32, 2, 0, rng, jitter=0.22, squash=(1.0, 0.85, 0.70), flatten_z=0.0)
    # Rust-coloured ore veins poking out of the rock: 4-sided spikes in a second material slot.
    spikes = [
        ((0.16, 0.02, 0.30), (0.2, 0.9, 0.0)),
        ((-0.15, 0.08, 0.26), (0.3, -0.8, 0.2)),
        ((0.02, -0.16, 0.22), (-0.6, 0.1, 0.4)),
        ((-0.05, 0.14, 0.20), (0.5, 0.2, -0.3)),
        ((0.10, -0.05, 0.36), (-0.3, 0.4, 0.6)),
    ]
    for loc, rot in spikes:
        add_cone(bm, loc, rot, 0.055, 0.0, 0.16, segments=4, mat_index=1)
    finalize(bm, "SM_Ore_Iron_01", [("M_Craft_Rock", PALETTE["iron"]), ("M_Craft_OreVein", PALETTE["rust"])])


def build_herb():
    reset_scene()
    rng = random.Random(404)
    bm = bmesh.new()
    # Seven flat blade ribbons bending outward (quad strips, 3 segments each).
    for i in range(7):
        ang = (i / 7.0) * math.tau + rng.uniform(-0.25, 0.25)
        lean = rng.uniform(0.30, 0.65)
        height = rng.uniform(0.26, 0.42)
        width = rng.uniform(0.022, 0.032)
        segs = 3
        out = Vector((math.cos(ang), math.sin(ang), 0.0))
        side = Vector((-math.sin(ang), math.cos(ang), 0.0))
        base = Vector((out.x * 0.035, out.y * 0.035, 0.0))

        ring_verts = []
        for s in range(segs + 1):
            t = s / float(segs)
            center = base + out * (lean * t * t) + Vector((0.0, 0.0, height * t))
            half = width * (1.0 - 0.8 * t) * 0.5
            ring_verts.append((bm.verts.new(center - side * half), bm.verts.new(center + side * half)))

        for s in range(segs):
            l0, r0 = ring_verts[s]
            l1, r1 = ring_verts[s + 1]
            face = bm.faces.new((l0, r0, r1, l1))
            face.material_index = 0

    finalize(bm, "SM_Herb_Spirit_01", [("M_Craft_Herb", PALETTE["herb"])])


def build_plank():
    reset_scene()
    bm = bmesh.new()
    # Three sawn planks stacked with loose offsets and small yaw jitter.
    planks = [
        ((0.00, 0.00, 0.022), (0.0, 0.0, 0.06), (0.90, 0.20, 0.040)),
        ((0.03, 0.01, 0.062), (0.0, 0.0, -0.05), (0.86, 0.19, 0.036)),
        ((-0.02, 0.00, 0.100), (0.0, 0.0, 0.12), (0.80, 0.18, 0.036)),
    ]
    for loc, rot, scale in planks:
        add_cube(bm, loc, rot, scale, 0)
    finalize(bm, "SM_Plank_01", [("M_Craft_Wood", PALETTE["wood"])])


def main():
    os.makedirs(SRC_DIR, exist_ok=True)
    os.makedirs(EXP_DIR, exist_ok=True)
    build_branch_pile()
    build_stone()
    build_iron_ore()
    build_herb()
    build_plank()
    print("DONE initial item batch")


if __name__ == "__main__":
    main()
