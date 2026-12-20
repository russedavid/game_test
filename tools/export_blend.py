"""Single-asset export worker. Load the artist's file without running its scripts."""
import sys
from pathlib import Path
import bpy

source, dest = (Path(p).resolve() for p in sys.argv[1:3])
if bpy.ops.wm.open_mainfile(filepath=str(source), load_ui=False, use_scripts=False) != {'FINISHED'}:
    raise RuntimeError(f"Could not open {source}")
scene = bpy.context.scene
if not any(o.type in {"MESH","CURVE","FONT","SURFACE"} for o in scene.objects):
    raise ValueError("Active scene has no geometry")
for im in bpy.data.images:
    if im.source == "FILE" and im.users and not im.packed_file:
        if not Path(bpy.path.abspath(im.filepath,library=im.library)).is_file():
            raise FileNotFoundError(f"Missing image {im.filepath}, pack textures before saving")

# Curves remain editable in the original file. Conversion happens only in RAM.
curves=[o for o in scene.objects if o.type in {"CURVE","FONT","SURFACE"} and o.visible_get()]
if curves:
    bpy.ops.object.select_all(action="DESELECT")
    for obj in curves:
        obj.select_set(True)
    bpy.context.view_layer.objects.active=curves[0]
    if bpy.ops.object.convert(target="MESH")!={'FINISHED'}:
        raise RuntimeError("Failed to convert curves for glTF")
rigged=any(o.type=='ARMATURE' for o in scene.objects)
# Optional one-scene motion in the December masters. Default exports
# continue to leave the game's procedural rigs and placements alone.
motion=bool(scene.get("EIS_export_motion",False))
params={}
if motion:
    # Keep the skinned surfaces at the glTF scene root. The single root
    # joint carries the pose. Blender keeps its editable armature object.
    if rigged:
        params["export_armature_object_remove"]=True
    params.update(export_animation_mode="SCENE",export_anim_scene_split_object=False,
                  export_frame_range=True,export_force_sampling=True,export_extras=True,
                  export_current_frame=False)
result=bpy.ops.export_scene.gltf(
    **params,
    filepath=str(dest), export_format="GLB", use_active_scene=True, use_visible=True,
    export_yup=True, export_apply=not rigged, export_animations=motion, export_skins=True,
    export_morph=True, export_morph_normal=True,
    export_image_format="AUTO", export_materials="EXPORT",export_vertex_color="ACTIVE",
    export_texcoords=True, export_normals=True, export_lights=False, export_cameras=False)
if result!={'FINISHED'} or not dest.is_file():
    raise RuntimeError("glTF export did not finish")
