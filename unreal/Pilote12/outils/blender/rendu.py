# Rendus de presentation Cycles (carte graphique, debruitage) : studio trois points, fond neutre.
#   blender --background --factory-startup --python rendu.py -- --heros arnaud --dossier X:\rendus [--vues face,troisquart,profil,dos,visage] [--ech 128]
import bpy, math, os, sys
from mathutils import Vector
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import heros as H

V = Vector

def studio(P):
    sc = bpy.context.scene
    sc.render.engine = "CYCLES"
    pr = bpy.context.preferences.addons["cycles"].preferences
    for t in ("OPTIX", "CUDA"):
        try:
            pr.compute_device_type = t; pr.get_devices()
            if any(d.type == t for d in pr.devices): break
        except Exception: pass
    for d in pr.devices: d.use = d.type != "CPU"
    sc.cycles.device = "GPU"
    sc.cycles.samples = int(H.arg("--ech", "160")); sc.cycles.use_denoising = True
    try: sc.cycles.denoiser = "OPTIX"
    except Exception: pass
    sc.render.resolution_x = 1080; sc.render.resolution_y = 1350
    sc.view_settings.view_transform = "AgX"; sc.view_settings.look = "AgX - Punchy"
    w = bpy.data.worlds.new("Studio"); sc.world = w; w.use_nodes = True
    w.node_tree.nodes["Background"].inputs[0].default_value = (0.32, 0.33, 0.35, 1); w.node_tree.nodes["Background"].inputs[1].default_value = 0.2
    # sol et fond courbe (cyclorama) gris neutre
    bpy.ops.mesh.primitive_plane_add(size=30, location=(0, 0, 0)); sol = bpy.context.object
    m = bpy.data.materials.new("Fond"); m.use_nodes = True
    m.node_tree.nodes["Principled BSDF"].inputs["Base Color"].default_value = (0.36, 0.37, 0.39, 1)
    m.node_tree.nodes["Principled BSDF"].inputs["Roughness"].default_value = 0.8
    sol.data.materials.append(m)
    bpy.ops.mesh.primitive_cylinder_add(radius=12, depth=20, location=(0, 0, 10)); cy = bpy.context.object
    cy.data.materials.append(m)
    for p in cy.data.polygons: p.use_smooth = True
    h = P["teteC"] + P["R"]
    def lumiere(nom, pos, energie, taille, coul=(1, 1, 1)):
        bpy.ops.object.light_add(type="AREA", location=pos); L = bpy.context.object; L.name = nom
        L.data.energy = energie; L.data.size = taille; L.data.color = coul
        d = V((0, 0, h * 0.6)) - V(pos); L.rotation_euler = d.to_track_quat("-Z", "Y").to_euler()
    s = h / 1.8
    lumiere("Principale", (-2.2 * s, -2.6 * s, 2.6 * s), 380 * s * s, 1.6 * s, (1.0, 0.96, 0.9))
    lumiere("Debouchage", (2.6 * s, -2.0 * s, 1.4 * s), 90 * s * s, 2.5 * s, (0.85, 0.9, 1.0))
    lumiere("Contour", (1.2 * s, 2.8 * s, 2.8 * s), 350 * s * s, 1.0 * s, (1.0, 0.95, 0.9))
    lumiere("Contour2", (-1.8 * s, 2.4 * s, 2.0 * s), 200 * s * s, 1.0 * s, (0.9, 0.95, 1.0))

def camera(vue, P):
    h = P["teteC"] + P["R"]; C = P["teteC"]
    cam = bpy.data.objects.get("Cam") or bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
    if cam.name not in bpy.context.scene.collection.objects: bpy.context.scene.collection.objects.link(cam)
    bpy.context.scene.camera = cam
    cam.data.lens = 85
    if vue == "visage":
        cible = V((0, 0, C - 0.02 * P["R"])); dist = P["R"] * 11; az = -18
        cam.data.lens = 100
    else:
        cible = V((0, 0, h * 0.5)); dist = h * 3.6
        az = {"face": 0, "troisquart": -38, "profil": -90, "dos": 180}[vue]
    a = math.radians(az)
    pos = cible + V((math.sin(a) * dist * -1, -math.cos(a) * dist, dist * 0.08))
    cam.location = pos; cam.rotation_euler = (cible - pos).to_track_quat("-Z", "Y").to_euler()
    cam.data.dof.use_dof = vue == "visage"; cam.data.dof.focus_distance = (cible - pos).length - P["R"]; cam.data.dof.aperture_fstop = 4.0

if __name__ == "__main__":
    heros = H.arg("--heros", "arnaud"); dossier = H.arg("--dossier", "."); os.makedirs(dossier, exist_ok=True)
    ob, arm, P = H.construire(heros)
    pose = H.arg("--pose")
    if pose:
        import animations; animations.tout(arm, P); animations.poser(arm, pose, float(H.arg("--image", "0")))
    studio(P)
    for vue in H.arg("--vues", "face,troisquart,profil,dos,visage").split(","):
        camera(vue, P)
        bpy.context.scene.render.filepath = os.path.join(dossier, f"{heros}-{vue}{'-' + pose if pose else ''}.png")
        bpy.ops.render.render(write_still=True)
        print("RENDU", bpy.context.scene.render.filepath)
