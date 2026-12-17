"""Loups de la cote aux loups : importe Wolf.glb (Quaternius, CC0, via poly.pizza) en maillage squelettique
avec ses animations, puis cree M_MzLoup (pelage procedural, givre a +7, yeux qui luisent a -7) et l'applique.
Source : unreal/Pilote12/PolyHaven-sources/modeles/quaternius_wolf/Wolf.glb"""
import os, unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools()
SRC = os.path.normpath(os.path.join(unreal.Paths.project_dir(), "..", "PolyHaven-sources", "modeles", "quaternius_wolf", "Wolf.glb"))
DEST = "/Game/MozaPilote/Loup"
J = []
if not EAL.does_directory_exist(DEST) or not [a for a in EAL.list_assets(DEST, False) if "Wolf" in a]:
    t = unreal.AssetImportTask(); t.filename = SRC; t.destination_path = DEST; t.automated = True; t.replace_existing = True; t.save = True
    tools.import_asset_tasks([t])
for a in EAL.list_assets(DEST, True):
    o = EAL.load_asset(a); J.append("%s %s" % (a, o.get_class().get_name() if o else "?"))
mpc = EAL.load_asset("/Game/MozaPilote/MPC_MzNiveau")
nom = "/Game/MozaPilote/M_MzLoup"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = tools.create_asset("M_MzLoup", "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("used_with_skeletal_mesh", True)
def par(nm, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -1100, y)
    e.set_editor_property("parameter_name", nm); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nm); return e
def sc(nm, v, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -1100, y); e.set_editor_property("parameter_name", nm); e.set_editor_property("default_value", v); return e
def cu(ins, code, out, y):
    c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -500, y); L = []
    for nm in ins:
        e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L.append(e)
    c.set_editor_property("inputs", L); c.set_editor_property("output_type", out); c.set_editor_property("code", code); return c
F3 = unreal.CustomMaterialOutputType.CMOT_FLOAT3; F1 = unreal.CustomMaterialOutputType.CMOT_FLOAT1
lp = lib.create_material_expression(m, unreal.MaterialExpressionLocalPosition, -1100, -400)
nv = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -1100, -300)
clair = sc("Clair", 0.0, -200); oeil = sc("Oeil", 0.0, -100)
gi = par("Givre", 0); br = par("Braise", 100); ne = par("Neige", 200)
FUR = r"""
float h(float3 p){ p = frac(p * 0.3183099 + 0.1); p *= 17.0; return frac(p.x * p.y * p.z * (p.x + p.y + p.z)); }
"""
coul = cu(["LP", "N", "Clair", "Oeil", "Givre", "Neige"], r"""
float3 q = LP * 0.9;
float m1 = frac(sin(dot(floor(q * float3(1.0, 1.0, 0.25)), float3(12.9898, 78.233, 37.719))) * 43758.5453);
float m2 = frac(sin(dot(floor(q * float3(3.0, 3.0, 0.6)), float3(39.3468, 11.135, 83.155))) * 24634.6345);
float poil = 0.72 + 0.2 * m1 + 0.16 * m2;
float3 dos = float3(0.105, 0.1, 0.092), ventre = float3(0.42, 0.4, 0.36);
float3 c = lerp(dos, ventre, Clair) * poil;
float haut = saturate(N.z);
c = lerp(c, float3(0.86, 0.92, 1.0), saturate(Givre) * (0.25 + 0.6 * haut * haut));
c = lerp(c, float3(0.9, 0.92, 0.95), saturate(Neige - 0.6) * haut * haut * 0.6);
return lerp(c, float3(0.02, 0.02, 0.02), Oeil);""", F3, -350)
for k, b in (("LP", lp), ("N", nv), ("Clair", clair), ("Oeil", oeil), ("Givre", gi), ("Neige", ne)): lib.connect_material_expressions(b, "", coul, k)
lib.connect_material_property(coul, "", P.MP_BASE_COLOR)
emi = cu(["Oeil", "Braise", "Givre"], "return Oeil * (float3(14.0, 3.2, 0.4) * saturate(Braise) + float3(0.5, 1.6, 3.0) * saturate(Givre) * 0.6);", F3, 0)
for k, b in (("Oeil", oeil), ("Braise", br), ("Givre", gi)): lib.connect_material_expressions(b, "", emi, k)
lib.connect_material_property(emi, "", P.MP_EMISSIVE_COLOR)
rug = cu(["Oeil", "Givre"], "return lerp(lerp(0.85, 0.55, saturate(Givre)), 0.15, Oeil);", F1, 250)
for k, b in (("Oeil", oeil), ("Givre", gi)): lib.connect_material_expressions(b, "", rug, k)
lib.connect_material_property(rug, "", P.MP_ROUGHNESS)
lib.recompile_material(m); EAL.save_loaded_asset(m)
# instances par emplacement : Main (dos), Main_Light (ventre), Eyes_Black (yeux), Nose (truffe)
def mi(n, cl, oe):
    c = "/Game/MozaPilote/Loup/" + n
    if EAL.does_asset_exist(c): EAL.delete_asset(c)
    x = tools.create_asset(n, "/Game/MozaPilote/Loup", unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    lib.set_material_instance_parent(x, m); lib.set_material_instance_scalar_parameter_value(x, "Clair", cl); lib.set_material_instance_scalar_parameter_value(x, "Oeil", oe)
    EAL.save_asset(c); return x
MIs = {"Main": mi("MI_MzLoup_Dos", 0.0, 0.0), "Main_Light": mi("MI_MzLoup_Ventre", 1.0, 0.0), "Eyes_Black": mi("MI_MzLoup_Yeux", 0.0, 1.0), "Nose": mi("MI_MzLoup_Truffe", 0.0, 0.92)}
for a in EAL.list_assets(DEST, True):
    o = EAL.load_asset(a)
    if isinstance(o, unreal.SkeletalMesh):
        mats = o.get_editor_property("materials")
        for sm in mats:
            k = str(sm.get_editor_property("material_slot_name"))
            for key, x in MIs.items():
                if k == key or k.startswith(key + "_") and not (key == "Main" and "Light" in k): sm.set_editor_property("material_interface", x)
            J.append("emplacement %s -> %s" % (k, sm.get_editor_property("material_interface").get_name()))
        o.set_editor_property("materials", mats); EAL.save_loaded_asset(o)
        b = o.get_bounds(); J.append("bornes %s %s" % (b.origin, b.box_extent))
open(os.path.join(unreal.Paths.project_saved_dir(), "mz_loup.txt"), "w").write("\n".join(J))
