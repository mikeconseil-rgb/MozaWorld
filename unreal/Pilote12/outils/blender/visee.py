"""Exporter les appuis, la locomotion, les sauts et la visée avec Blender."""
import bpy, os, sys
sys.path.insert(0,os.path.dirname(__file__))
import heros, animations

for enfant in (False,True):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    p = heros.proportions(enfant)
    arm = heros.squelette(p,not enfant)
    animations.tout(arm,p,visee_mobile=enfant)
    scene=bpy.context.scene
    scene.render.fps=30
    clips = ["repos", "marche", "course", "saut_elan", "saut_air", "saut_reception"]
    if enfant:
        clips.extend(["visee", "visee_elan", "visee_reception", "ViseeMobile"])
        clips.extend("visee_"+d for d in (
            "avant_droite", "droite", "arriere_droite", "arriere",
            "arriere_gauche", "gauche", "avant_gauche"))
    for clip in clips:
        act = bpy.data.actions[clip]
        arm.animation_data.action = act
        scene.frame_start,scene.frame_end = map(int,act.frame_range)
        nom = clip if clip=="ViseeMobile" else ("Arnaud_" if enfant else "Origine_") + clip
        bpy.ops.export_scene.fbx(filepath=os.path.join(sys.argv[-1],nom+".fbx"),
            object_types={'ARMATURE'}, add_leaf_bones=False, bake_anim=True,
            bake_anim_use_all_actions=False, bake_anim_use_nla_strips=False,
            axis_forward="-Y",axis_up="Z",apply_scale_options="FBX_SCALE_ALL")
