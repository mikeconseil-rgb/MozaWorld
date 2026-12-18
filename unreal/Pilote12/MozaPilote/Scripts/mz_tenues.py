"""Import des costumes seuls. Les animations et les héros d'origine restent intacts."""
import os
import unreal

dossier = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../outils/blender/export'))
for hero in ('Origine','Arnaud'):
    nom = 'Tenue' + hero
    base = '/Game/MozaPilote/Heros/' + hero
    t = unreal.AssetImportTask()
    t.filename = os.path.join(dossier,nom+'.fbx')
    t.destination_path = '/Game/MozaPilote/Tenues'
    t.destination_name = nom
    t.automated = True
    t.replace_existing = True
    t.save = True
    o = unreal.FbxImportUI()
    o.set_editor_property('automated_import_should_detect_type',False)
    o.import_mesh = True
    o.import_as_skeletal = True
    o.import_animations = False
    o.import_materials = False
    o.import_textures = False
    o.create_physics_asset = False
    o.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
    o.skeleton = unreal.load_asset(base+'/'+hero.lower()+'_Skeleton')
    assert o.skeleton
    o.skeletal_mesh_import_data.set_editor_property('normal_import_method',unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS)
    t.options = o
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
    mesh = unreal.load_asset(t.destination_path + '/' + nom)
    assert isinstance(mesh,unreal.SkeletalMesh)
    unreal.log('TENUE_OK '+nom+' '+str([str(s.material_slot_name) for s in mesh.materials]))
