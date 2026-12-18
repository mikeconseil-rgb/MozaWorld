"""Exporter uniquement le cycle de marche en visée avec Blender."""
import bpy, os, sys
sys.path.insert(0,os.path.dirname(__file__))
import heros, animations

bpy.ops.wm.read_factory_settings(use_empty=True)
p = heros.proportions(True)
arm = heros.squelette(p)
animations.tout(arm,p,visee_mobile=True)
arm.animation_data.action=bpy.data.actions["ViseeMobile"]
scene=bpy.context.scene
scene.render.fps=30
scene.frame_start=0
scene.frame_end=24
bpy.ops.export_scene.fbx(filepath=os.path.join(sys.argv[-1],"ViseeMobile.fbx"),
    object_types={'ARMATURE'}, add_leaf_bones=False, bake_anim=True,
    bake_anim_use_all_actions=False, bake_anim_use_nla_strips=False,
    axis_forward="-Y",axis_up="Z",apply_scale_options="FBX_SCALE_ALL")
