"""Importer le cycle de marche en visée sur le squelette d'Arnaud."""
import os, unreal
t=unreal.AssetImportTask()
t.filename=os.path.abspath(os.path.join(os.path.dirname(__file__),'../../outils/blender/export/ViseeMobile.fbx'))
t.destination_path='/Game/MozaPilote/Tenues'
t.destination_name='ViseeMobile'
t.automated=True
t.save=True
t.replace_existing=True
o=unreal.FbxImportUI()
o.set_editor_property('automated_import_should_detect_type',False)
o.import_mesh=False
o.import_animations=True
o.import_as_skeletal=True
o.mesh_type_to_import=unreal.FBXImportType.FBXIT_ANIMATION
o.skeleton=unreal.load_asset('/Game/MozaPilote/Heros/Arnaud/arnaud_Skeleton')
o.anim_sequence_import_data.set_editor_property('animation_length', unreal.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME)
t.options=o
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
unreal.log("MZVISEE "+str(t.imported_object_paths))
assert t.imported_object_paths
