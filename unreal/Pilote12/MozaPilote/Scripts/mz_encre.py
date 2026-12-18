"""Génère M_Encre pour UE 5.9. Lancer via -run=pythonscript avec -AllowCommandletRendering.

Effet d'image après tone mapping, sans dépendance aux normales du GBuffer.
Contrôle en jeu par -MzEncre=0.8 ou -MzSansEncre.
"""
import unreal

DOSSIER = "/Game/MozaPilote/Tenues"
NOM = "M_Encre"
EAL = unreal.EditorAssetLibrary
MEL = unreal.MaterialEditingLibrary

HLSL = r"""
// SceneTextureFetch utilise les UV et le rectangle propres à chaque texture.
// La profondeur reste à la résolution de rendu quand TSR agrandit la couleur.
float3 sourceRGB = Papier.rgb;
float3 rgb = saturate(sourceRGB);
float3 luma = float3(0.2126, 0.7152, 0.0722);
float y = dot(rgb, luma);
float2 taille = GetSceneTextureViewSize(PPI_PostProcessInput0).xy;
float rayon = clamp(taille.y / 950.0, 1.0, 1.65);
float2 pasZ = clamp(rayon * GetSceneTextureViewSize(PPI_SceneDepth).xy / taille, 0.72, 1.65);
float z = clamp(Relief.r, 1.0, 100000.0);

// Couverture sous-pixel. Le trait principal est du côté du fond afin de
// ne pas ronger les doigts ou les mèches. Une seconde dérivée relative
// écarte les rampes douces et les sols vus en incidence rasante.
float4 axes = float4(
    SceneTextureFetch(PPI_SceneDepth, float2(pasZ.x,0)).r,
    SceneTextureFetch(PPI_SceneDepth, float2(-pasZ.x,0)).r,
    SceneTextureFetch(PPI_SceneDepth, float2(0,pasZ.y)).r,
    SceneTextureFetch(PPI_SceneDepth, float2(0,-pasZ.y)).r);
float4 diagonales = float4(
    SceneTextureFetch(PPI_SceneDepth, pasZ).r,
    SceneTextureFetch(PPI_SceneDepth, -pasZ).r,
    SceneTextureFetch(PPI_SceneDepth, pasZ * float2(1,-1)).r,
    SceneTextureFetch(PPI_SceneDepth, pasZ * float2(-1,1)).r);
float zProche = min(z,min(min(min(axes.x,axes.y),min(axes.z,axes.w)),
                          min(min(diagonales.x,diagonales.y),min(diagonales.z,diagonales.w))));
float4 da = clamp((z-clamp(axes,1.0,100000.0))/z, -1.0, 1.0);
float4 dd = clamp((z-clamp(diagonales,1.0,100000.0))/z, -1.0, 1.0);
float4 courbure = float4(da.x+da.y,da.z+da.w,dd.x+dd.y,dd.z+dd.w);
float4 poids = float4(0.34,0.34,0.17,0.17);
float dehors = dot(smoothstep(0.012,0.095,courbure),poids);
float dedans = dot(smoothstep(0.012,0.095,-courbure),poids);
float silhouette = saturate(1.40*dehors + 0.41*dedans);
silhouette *= 1.0 - 0.93*smoothstep(1300.0, 6500.0, zProche);

// Les plis et les traits du visage ont parfois la même profondeur.
// Quatre lectures bilinéaires sur les diagonales dessinent le côté sombre
// d'une limite de valeur. Les faibles contrastes du grain restent intacts.
float2 d = float2(0.83,0.83)*rayon;
float2 e = float2(-d.x,d.y);
float3 a0 = SceneTextureFetch(PPI_PostProcessInput0, d).rgb;
float3 a1 = SceneTextureFetch(PPI_PostProcessInput0,-d).rgb;
float3 b0 = SceneTextureFetch(PPI_PostProcessInput0, e).rgb;
float3 b1 = SceneTextureFetch(PPI_PostProcessInput0,-e).rgb;
float4 voisins = float4(dot(a0,luma),dot(a1,luma),dot(b0,luma),dot(b1,luma));

// La profondeur ne voit ni la vapeur ni les voiles de chaleur. Mesurer
// aussi la couleur finale évite d'encrer un objet masqué par la brume.
float3 ecart = max(abs(a0-a1),abs(b0-b1));
float lisible = smoothstep(0.017,0.128,max(max(ecart.r,ecart.g),ecart.b));
silhouette *= lisible;
float moyenne = dot(voisins,float4(0.25,0.25,0.25,0.25));
float contraste = length(voisins.xz-voisins.yw);
float detail = smoothstep(0.083,0.34,contraste)*smoothstep(0.008,0.123,moyenne-y);
detail *= 1.0-0.87*smoothstep(900.0,4400.0,zProche);
// Une brindille isolée devant le ciel n'a pas le poids d'un mur.
// Si les voisins alternent clair et sombre, alléger les petites hachures.
float grain = abs((voisins.x+voisins.y)-(voisins.z+voisins.w));
float fin = smoothstep(900.0,3100.0,zProche)*smoothstep(0.13,0.54,grain);
silhouette *= 1.0-0.69*fin;
detail *= 1.0-0.76*fin;

// Les aplats s'installent surtout dans les demi-teintes du premier plan.
// Transitions continues autour des seuils, sans trame qui scintille en mouvement.
float niveau = y*8.0;
float bande = (floor(niveau)+smoothstep(0.26,0.74,frac(niveau)))*0.125;
float zone = smoothstep(0.055,0.24,y)*(1.0-smoothstep(0.67,0.93,y));
zone *= 1.0-0.78*smoothstep(2400.0,10500.0,z);
// Laisser de l'air dans les blancs froids, où un seuil franc
// amplifierait les petits écarts de l'éclairage indirect en mouvement.
float neige = smoothstep(.33,.52,y)*smoothstep(.07,.20,rgb.b-rgb.r);
float valeur = lerp(y,bande,(.62-.31*neige)*zone*lerp(.36,1.,smoothstep(110.,365.,z)));
float chaud = smoothstep(0.025,0.32,rgb.r-rgb.b);
float lumiere = smoothstep(0.48,0.94,y);
float3 froid = float3(0.72,0.84,1.03);
float3 ambre = float3(1.045,0.986,0.935);
float3 teinte = lerp(froid,ambre,chaud);
teinte = lerp(teinte,float3(1.0,0.99,0.97),lumiere*0.76);
// La pierre claire reste du grès, l'or et les flammes gardent leur éclat.
float pigment = smoothstep(0.38,0.82,rgb.r-rgb.b);
float3 lavis = valeur*teinte + (rgb-y)*lerp(0.85,1.04,chaud*pigment);
lavis += float3(0.012,0.019,0.042)*(1.0-smoothstep(0.0,0.44,y));
float3 encre = float3(0.012,0.016,0.045);
float trait = max(0.89*silhouette,0.57*detail);
trait *= 1.0 - 0.68*smoothstep(0.69,0.98,y)*chaud;
// Réunir les plans lointains dans une couleur d'encre commune.
// Les fissures et les vitraux chauds du premier plan gardent leur éclat.
float ciel = smoothstep(16000.,65000.,z)*smoothstep(.28,.88,y);
float3 azur = float3(.31,.44,.67);
float3 horizon = lerp(azur,float3(.76,.48,.33),smoothstep(-.11,.17,rgb.r-rgb.b));
float3 nuages = lerp(lavis*.63, horizon*y + (rgb-y)*.62, .78);
lavis = lerp(lavis,nuages,ciel*(1.-.76*pigment));
// Perspective atmosphérique : séparer les crêtes du plan jouable.
float air = smoothstep(12200.,48000.,z)*(1.-smoothstep(56000.,112000.,z));
lavis = lerp(lavis,horizon*.62,air*.41);
float3 resultRGB = lerp(saturate(lavis),encre,trait);
// Deux lectures le long du trait pour adoucir les escaliers des détails
// éloignés. On évite de lisser le visage et les contours de mouvement.
float2 grad = float2(voisins.x-voisins.y-voisins.z+voisins.w,
                     voisins.x-voisins.y+voisins.z-voisins.w);
float2 tangente = float2(-grad.y,grad.x)*rsqrt(dot(grad,grad)+.0004);
float2 p = tangente*rayon*.82;
float3 voisinTrait = .5*(SceneTextureFetch(PPI_PostProcessInput0,p).rgb+
                         SceneTextureFetch(PPI_PostProcessInput0,-p).rgb);
float poidsTrait = .38*smoothstep(320.,1100.,zProche)*smoothstep(.115,.52,contraste);
resultRGB += clamp(voisinTrait-rgb,-.22,.22)*poidsTrait*(1.-.78*trait);
resultRGB = saturate(resultRGB);
return lerp(sourceRGB, resultRGB + max(sourceRGB-1.0,0.0), saturate(ForceEncre));
"""


def generer():
    chemin = DOSSIER + "/" + NOM
    if EAL.does_asset_exist(chemin):
        mat = EAL.load_asset(chemin)
        if not isinstance(mat, unreal.Material):
            raise TypeError("Matériau attendu dans " + chemin)
        MEL.delete_all_material_expressions(mat)
    else:
        mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
            NOM, DOSSIER, unreal.Material, unreal.MaterialFactoryNew())
    mat.set_editor_property("material_domain", unreal.MaterialDomain.MD_POST_PROCESS)
    mat.set_editor_property("blendable_location", unreal.BlendableLocation.BL_SCENE_COLOR_AFTER_TONEMAPPING)

    # Les deux nœuds SceneTexture déclarent les ressources utilisées par
    # le HLSL au compilateur et fournissent les valeurs du pixel central.
    couleur = MEL.create_material_expression(mat, unreal.MaterialExpressionSceneTexture, -800, -290)
    source = getattr(unreal.SceneTextureId, "PPI_POST_PROCESS_INPUT0", None)
    if source is None:
        source = unreal.SceneTextureId.PPI_POST_PROCESS_INPUT_0
    couleur.set_editor_property("scene_texture_id", source)
    profondeur = MEL.create_material_expression(mat, unreal.MaterialExpressionSceneTexture, -800, 0)
    profondeur.set_editor_property("scene_texture_id", unreal.SceneTextureId.PPI_SCENE_DEPTH)
    force = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 270)
    force.set_editor_property("parameter_name", "ForceEncre")
    force.set_editor_property("default_value", 0.8)
    force.set_editor_property("slider_min", 0.0)
    force.set_editor_property("slider_max", 1.0)

    trait = MEL.create_material_expression(mat, unreal.MaterialExpressionCustom, -330, 0)
    liens = [("Papier", couleur, "Color"), ("Relief", profondeur, "Color"), ("ForceEncre", force, "")]
    entrees = []
    for nom, _, _ in liens:
        broche = unreal.CustomInput()
        broche.set_editor_property("input_name", nom)
        entrees.append(broche)
    trait.set_editor_property("inputs", entrees)
    trait.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    trait.set_editor_property("code", HLSL)
    for nom, noeud, sortie in liens:
        if not MEL.connect_material_expressions(noeud, sortie, trait, nom):
            raise RuntimeError("Connexion impossible pour " + nom)
    if not MEL.connect_material_property(trait, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("Connexion impossible à la sortie du matériau")
    MEL.recompile_material(mat)
    if not EAL.save_loaded_asset(mat, only_if_is_dirty=False):
        raise RuntimeError("Échec de sauvegarde de " + chemin)
    unreal.log("ENCRE_OK " + chemin)


generer()
