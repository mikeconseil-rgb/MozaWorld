"""Génère le matériau des quartiers. UV locaux métriques et famille dans l'alpha."""
import unreal as ue

path = '/Game/MozaPilote'
name = 'M_Quartiers'
assets = ue.EditorAssetLibrary
lib = ue.MaterialEditingLibrary
mat = assets.load_asset(path+'/'+name) if assets.does_asset_exist(path+'/'+name) else None
if mat:
    lib.delete_all_material_expressions(mat)
else:
    mat = ue.AssetToolsHelpers.get_asset_tools().create_asset(
        name, path, ue.Material, ue.MaterialFactoryNew())

def node(kind, x, y):
    return lib.create_material_expression(mat, kind, x, y)

vertex = node(ue.MaterialExpressionVertexColor, -1150, -150)
uv = node(ue.MaterialExpressionTextureCoordinate, -1150, 140)
normal = node(ue.MaterialExpressionVertexNormalWS, -1150, 380)
sources = dict(Fam=(vertex,'A'), Tint=(vertex,''), XY=(uv,''), Nrm=(normal,''))

def sortie(prop, keys, code, y, rgb=False):
    shader = node(ue.MaterialExpressionCustom, -480, y)
    pins = []
    for key in keys:
        pin = ue.CustomInput()
        pin.set_editor_property('input_name', key)
        pins.append(pin)
    shader.set_editor_property('inputs', pins)
    typ = ue.CustomMaterialOutputType
    shader.set_editor_property('output_type', typ.CMOT_FLOAT3 if rgb else typ.CMOT_FLOAT1)
    shader.set_editor_property('code', 'float m = floor(Fam * 255.0 + 0.5);\n' + code)
    for key in keys:
        src, channel = sources[key]
        if not lib.connect_material_expressions(src,channel,shader,key):
            raise RuntimeError(key)
    if not lib.connect_material_property(shader,'',prop):
        raise RuntimeError(str(prop))

mp = ue.MaterialProperty
sortie(mp.MP_BASE_COLOR, ['Fam','Tint','XY','Nrm'], r"""
float2 p = XY.xy;
float fw = max(.0001,max(length(ddx(p)),length(ddy(p))));
float ink = 1.-smoothstep(.08,.45,fw);
float fine = 1.-smoothstep(.009,.085,fw);
float3 dye = pow(max(.001,Tint.rgb),1.38);
float3 wash = lerp(float3(.76,.81,.99), float3(1.08,1.01,.89), saturate(.39+Nrm.z*.57));
float2 cell = p * float2(1.18,2.42);
cell.x += .5 * fmod(abs(floor(cell.y)),2.);
float2 edge = abs(frac(cell)-.5);
float3 h = frac(floor(cell).xyx*float3(.1031,.11369,.13787));
h += dot(h,h.yzx+19.19);
float fleck = frac((h.x+h.y)*h.z)-.5;
float seam = smoothstep(.437,.49,max(edge.x,edge.y));
float q = p.y + .026*sin(p.x*2.2+p.y*2.)+.014*sin(5.6*p.x-p.y);
float shade = 1.;
if (m==1.) { // bois fendu
    shade = 1.+ink*(.09*sin(q*26.)-.33*smoothstep(.45,.49,abs(frac(p.y*3.)-.5)))+fine*.076*sin(q*149.);
} else if (m==2.) { // blocs appareillés
    shade = 1.+ink*(fleck*.29-seam*.33);
} else if (m==3.) { // bronze martelé
    shade = 1.+fine*.11*sin(68.*q)+ink*.13*fleck;
    dye = lerp(dye,float3(.13,.39,.31),smoothstep(.28,.5,fleck)*.42*ink);
} else if (m==4.) { // émail et verre épais
    shade = 1.+ink*.13*sin(p.x*7.+p.y*3.);
} else if (m==5.) { // sergé de laine
    shade = 1.+fine*.047*sin(128.*p.x+46.*p.y)*sin(154.*p.y);
} else if (m==8.) { // carnations chaudes, exemptes de la trame des habits
    dye = pow(max(.001,Tint.rgb),1.06);
    wash = lerp(float3(.92,.78,.72),float3(1.05,1.01,.96),saturate(.5+.5*Nrm.z));
} else if (m==10.) { // acier bruni
    dye = lerp(dye,float3(.21,.25,.31),.49);
    shade = 1.+fine*.05*sin(96.*q)+ink*fleck*.14;
} else if (m==9.) { // cuir huilé
    shade = 1.+fine*(.025*sin(76.*p.x+11.*sin(43.*p.y))+.032*sin(31.*p.y-58.*p.x));
    dye = lerp(dye,float3(.27,.11,.047),.17);
} else if (m==7.) { // couvertures en écailles
    shade = 1.-ink*.28*smoothstep(.423,.5,abs(frac(3.*p.y+.095*cos(15.*p.x))-.5));
}
return saturate(dye*wash*shade+float3(.009,.013,.023));
""", -350, True)
sortie(mp.MP_ROUGHNESS, ['Fam'], 'return m==10. ? .31 : m==8. ? .72 : m==9. ? .56 : m==3. ? .39 : m==4. ? .21 : m==1. ? .72 : m==7. ? .58 : .91;', 0)
sortie(mp.MP_METALLIC, ['Fam'], 'return m==10. ? .77 : m==3. ? .68 : 0.;', 180)
sortie(mp.MP_EMISSIVE_COLOR, ['Fam','Tint'], 'return Tint.rgb*(m==6. ? 1.65 : m==4. ? .065 : m==8. ? .085 : .0);', 350, True)
mat.set_editor_property('two_sided', True)
lib.recompile_material(mat)
if not assets.save_loaded_asset(mat, only_if_is_dirty=False):
    raise RuntimeError(name)
ue.log("QUARTIERS_OK")
