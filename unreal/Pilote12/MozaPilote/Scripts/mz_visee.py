"""Importer la locomotion, les sauts et la visée sur les squelettes d’origine."""
import os, unreal

def importer(hero, nom):
    t=unreal.AssetImportTask()
    t.filename=os.path.abspath(os.path.join(os.path.dirname(__file__),'../../outils/blender/export/'+nom+'.fbx'))
    t.destination_path='/Game/MozaPilote/Tenues'
    t.destination_name=nom
    t.automated=True
    t.save=True
    t.replace_existing=True
    o=unreal.FbxImportUI()
    o.set_editor_property('automated_import_should_detect_type',False)
    o.import_mesh=False
    o.import_animations=True
    o.import_as_skeletal=True
    o.mesh_type_to_import=unreal.FBXImportType.FBXIT_ANIMATION
    o.skeleton=unreal.load_asset('/Game/MozaPilote/Heros/'+hero+'/'+hero.lower()+'_Skeleton')
    o.anim_sequence_import_data.set_editor_property('animation_length', unreal.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME)
    t.options=o
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
    unreal.log("MZVISEE "+str(t.imported_object_paths))
    assert t.imported_object_paths

for hero in ('Origine','Arnaud'):
    for phase in ('repos','marche','course'):
        importer(hero,hero+'_'+phase)
    for phase in ('elan','air','reception'):
        importer(hero, hero+'_saut_'+phase)
for pose in ('visee','visee_elan','visee_reception'):
    importer('Arnaud','Arnaud_'+pose)
importer('Arnaud','ViseeMobile')
for direction in ('avant_droite','droite','arriere_droite','arriere',
                  'arriere_gauche','gauche','avant_gauche'):
    importer('Arnaud','Arnaud_visee_'+direction)
