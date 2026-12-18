"""Importer les corps et les gants sans écraser les héros de base. Les animations et les héros d'origine restent intacts."""
import os
import unreal

dossier = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../outils/blender/export'))
def importer(hero, famille):
    nom = famille + hero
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
    o.skeletal_mesh_import_data.set_editor_property('import_morph_targets', famille=='Tenue')
    t.options = o
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
    mesh = unreal.load_asset(t.destination_path + '/' + nom)
    assert isinstance(mesh,unreal.SkeletalMesh)
    if famille == 'Corps':
        slots = list(mesh.materials)
        for slot in slots:
            path = base + '/MI_' + str(slot.material_slot_name)
            if unreal.EditorAssetLibrary.does_asset_exist(path):
                slot.set_editor_property('material_interface', unreal.load_asset(path))
        mesh.set_editor_property('materials', slots)
    if not unreal.EditorAssetLibrary.save_loaded_asset(mesh, only_if_is_dirty=False):
        raise RuntimeError("Échec de sauvegarde du maillage " + nom)
    unreal.log('TENUE_OK '+nom+' '+str([str(s.material_slot_name) for s in mesh.materials]))

familles = ('Tenue',) if os.environ.get('MZ_TENUES_SEULES') == '1' else ('Corps','Tenue')
for hero in ('Origine','Arnaud'):
    for famille in familles:
        importer(hero, famille)
