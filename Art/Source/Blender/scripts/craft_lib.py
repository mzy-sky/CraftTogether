"""Shared helpers for CraftTogether Blender asset scripts (Blender 5.3, headless).

Style: Song-dynasty plain low-poly. Flat shading, single palette material per slot,
origin at ground centre, 1 Blender unit = 1 m.
"""

import bpy
import bmesh
import math
import os
from mathutils import Euler, Matrix, Vector

ROOT = r"D:\DevFolder\UE5\Game\craft_together"
SRC_ROOT = os.path.join(ROOT, "Art", "Source", "Blender")
EXP_ROOT = os.path.join(ROOT, "Art", "Export")

# Shared low-saturation palette (see Art/Source/Inkscape/UI/craft_palette.svg).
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
    "pine": (0.24, 0.33, 0.27),
    "bamboo": (0.42, 0.51, 0.33),
    "rooftile": (0.27, 0.31, 0.33),
    "paper": (0.93, 0.90, 0.80),
}

_MANIFEST = {}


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


def xform(loc, rot=(0.0, 0.0, 0.0), scale=(1.0, 1.0, 1.0)):
    return (
        Matrix.Translation(Vector(loc))
        @ Euler(rot, "XYZ").to_matrix().to_4x4()
        @ Matrix.Diagonal((scale[0], scale[1], scale[2], 1.0))
    )


def _paint(verts, mat_index):
    for v in verts:
        for f in v.link_faces:
            f.material_index = mat_index


def add_cone(bm, loc, rot, r1, r2, depth, segments=6, mat_index=0, scale=(1.0, 1.0, 1.0)):
    res = bmesh.ops.create_cone(
        bm, cap_ends=True, cap_tris=True, segments=segments,
        radius1=r1, radius2=r2, depth=depth, matrix=xform(loc, rot, scale),
    )
    _paint(res["verts"], mat_index)


def add_cube(bm, loc, rot, scale, mat_index=0):
    res = bmesh.ops.create_cube(bm, size=1.0, matrix=xform(loc, rot, scale))
    _paint(res["verts"], mat_index)


def add_ico(bm, loc, radius, subdiv=1, mat_index=0, squash=(1.0, 1.0, 1.0), rot=(0.0, 0.0, 0.0)):
    res = bmesh.ops.create_icosphere(bm, subdivisions=subdiv, radius=radius, matrix=xform(loc, rot, squash))
    _paint(res["verts"], mat_index)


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
    _paint(res["verts"], mat_index)


def add_blade(bm, ang, base_radius, lean, height, width, segs=3, mat_index=0):
    """One tapered, outward-bending ribbon blade (used for grass, herb leaves, bamboo leaves)."""
    out = Vector((math.cos(ang), math.sin(ang), 0.0))
    side = Vector((-math.sin(ang), math.cos(ang), 0.0))
    base = out * base_radius
    rings = []
    for s in range(segs + 1):
        t = s / float(segs)
        center = base + out * (lean * t * t) + Vector((0.0, 0.0, height * t))
        half = width * (1.0 - 0.85 * t) * 0.5
        rings.append((bm.verts.new(center - side * half), bm.verts.new(center + side * half)))
    for s in range(segs):
        l0, r0 = rings[s]
        l1, r1 = rings[s + 1]
        face = bm.faces.new((l0, r0, r1, l1))
        face.material_index = mat_index


def finalize(bm, name, category, material_colors):
    """Convert bmesh to an object, save .blend, export .fbx and record manifest data."""
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    me.validate()

    mat_names = []
    for mname, rgb in material_colors:
        me.materials.append(make_material(mname, rgb))
        mat_names.append(mname)

    obj = bpy.data.objects.new(name, me)
    bpy.context.scene.collection.objects.link(obj)

    tris = sum(max(0, len(p.vertices) - 2) for p in me.polygons)
    print("ASSET %s tris=%d verts=%d mats=%s" % (name, tris, len(me.vertices), ",".join(mat_names)))
    _MANIFEST[name] = (category, tris, len(me.vertices), ",".join(mat_names))

    src_dir = os.path.join(SRC_ROOT, category)
    exp_dir = os.path.join(EXP_ROOT, category)
    os.makedirs(src_dir, exist_ok=True)
    os.makedirs(exp_dir, exist_ok=True)

    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(src_dir, name + ".blend"))

    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.export_scene.fbx(
        filepath=os.path.join(exp_dir, name + ".fbx"),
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


def write_manifest(batch):
    """Append manifest lines for this batch: name,category,tris,verts,materials."""
    os.makedirs(EXP_ROOT, exist_ok=True)
    lines = ["%s,%s,%d,%d,%s" % (n, c, t, v, m) for n, (c, t, v, m) in sorted(_MANIFEST.items())]
    text = "\n".join(lines) + "\n"
    with open(os.path.join(EXP_ROOT, "manifest_%s.csv" % batch), "w", encoding="utf-8") as f:
        f.write(text)
    print("MANIFEST %s rows=%d" % (batch, len(lines)))
