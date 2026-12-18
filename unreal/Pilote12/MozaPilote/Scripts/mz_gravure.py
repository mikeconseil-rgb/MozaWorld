"""Patine des monuments de faction. Appliquer avec le commandlet Python Unreal."""
import unreal as ue

path = '/Game/MozaPilote'
name = 'M_Gravure'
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

paint = node(ue.MaterialExpressionCustom, -320, 0)
pins = []
sources = [('Tint', ue.MaterialExpressionVertexColor),
           ('WPos', ue.MaterialExpressionWorldPosition),
           ('Norm', ue.MaterialExpressionVertexNormalWS)]
for key, _ in sources:
    pin = ue.CustomInput()
    pin.set_editor_property('input_name', key)
    pins.append(pin)
paint.set_editor_property('inputs', pins)
paint.set_editor_property('output_type', ue.CustomMaterialOutputType.CMOT_FLOAT3)
paint.set_editor_property('code', r"""
// Projection dominante. Strates brisées, lavis et éraflures en espace monde.
float3 n = abs(Norm.xyz);
float2 uv = (n.z>max(n.x,n.y) ? WPos.xy : (n.x>n.y ? WPos.yz : WPos.xz))*.01;
float2 stroke = float2(uv.x+.19*uv.y,uv.y-.13*uv.x);
float3 x = floor(stroke.x*float3(.29,1.3,5.2));
float3 y = floor(stroke.y*float3(.75,4.1,34.)+x*.21);
float3 h = frac(x*.1031 + y*.11369);
h += dot(h,h.yzx+33.33);
h = frac((h.xxy+h.yzz)*h.zyx);
float footprint = max(length(ddx(uv)),length(ddy(uv)));
float3 weight = 1.-smoothstep(float3(.45,.09,.012),float3(1.3,.37,.044),footprint);
float grain = dot((h-.5)*weight,float3(.37,.29,.16));
float3 dye = Tint.rgb;
float v = dot(dye,float3(.28,.6,.12));
float3 clay = lerp(dye*dye,dye,.54);
float3 wash = lerp(clay*float3(.72,.83,.99),clay*float3(1.12,1.01,.87),saturate(.42+grain+Norm.z*.45));
return saturate(wash*(.92+grain)+float3(.018,.032,.045)*(1.-v));
""")
for i, (key, kind) in enumerate(sources):
    if not lib.connect_material_expressions(node(kind,-800,i*190),'',paint,key):
        raise RuntimeError(key)
for value, prop in [(.91,ue.MaterialProperty.MP_ROUGHNESS),(.18,ue.MaterialProperty.MP_SPECULAR)]:
    c = node(ue.MaterialExpressionConstant,-300,int(value*400)+225)
    c.set_editor_property('r',value)
    lib.connect_material_property(c,'',prop)
lib.connect_material_property(paint,'',ue.MaterialProperty.MP_BASE_COLOR)
mat.set_editor_property('two_sided', True)
lib.recompile_material(mat)
if not assets.save_loaded_asset(mat, only_if_is_dirty=False):
    raise RuntimeError(name)
ue.log("GRAVURE_OK")
