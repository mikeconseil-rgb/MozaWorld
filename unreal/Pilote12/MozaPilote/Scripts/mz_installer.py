"""MozaPilote : cree le materiau du sol (couleur par sommet). A lancer une fois dans l'editeur :
Tools > Execute Python Script, ou
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_installer.py" -AllowCommandletRendering
Valide sur le PC avec Unreal 5.9 (sans -AllowCommandletRendering, le materiau ne peut pas etre compile)."""
import unreal

DEST = "/Game/MozaPilote"
NOM = "M_MzSol"

if not unreal.EditorAssetLibrary.does_asset_exist(DEST + "/" + NOM):
    mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NOM, DEST, unreal.Material, unreal.MaterialFactoryNew())
    lib = unreal.MaterialEditingLibrary
    coul = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -400, 0)
    lib.connect_material_property(coul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    rug = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 200)
    rug.set_editor_property("r", 0.9)
    lib.connect_material_property(rug, "", unreal.MaterialProperty.MP_ROUGHNESS)
    mat.set_editor_property("two_sided", True)
    lib.recompile_material(mat)
    unreal.EditorAssetLibrary.save_asset(DEST + "/" + NOM)
    unreal.log("MozaPilote : materiau %s cree" % NOM)
else:
    unreal.log("MozaPilote : materiau deja la")
