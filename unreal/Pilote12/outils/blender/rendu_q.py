# Rendus Cycles des heros Quaternius (planches q-) : vues fixes en pose de repos, puis poses d'animation.
#   blender --background --factory-startup --python rendu_q.py -- --heros arnaud --dossier X:/rendus/q1 [--ech 64] [--vues face,troisquart,...] [--cpu]
import bpy, os, sys, math
from mathutils import Vector
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import quaternius as Q

heros = Q.arg("--heros", "origine"); dos = Q.arg("--dossier", "X:/rendus/q"); ech = int(Q.arg("--ech", "64"))
vues = Q.arg("--vues", "face,troisquart,profil,dos,visage,course,saut,visee,joie").split(",")
os.makedirs(dos, exist_ok=True)
arm, corps, pieces, s = Q.construire(heros); acts = Q.animations(arm, s)
sc = bpy.context.scene; sc.render.engine = "CYCLES"; sc.cycles.samples = ech; sc.cycles.use_denoising = True
if Q.arg("--cpu") is None:
    pr = bpy.context.preferences.addons["cycles"].preferences; pr.compute_device_type = "OPTIX"; pr.get_devices()
    for d in pr.devices: d.use = True
    sc.cycles.device = "GPU"
sc.render.resolution_x, sc.render.resolution_y = 1080, 1350; sc.view_settings.view_transform = "AgX"; sc.view_settings.look = "AgX - Punchy"
w = bpy.data.worlds.new("Monde"); sc.world = w; w.use_nodes = True; w.node_tree.nodes["Background"].inputs[0].default_value = (0.16, 0.17, 0.19, 1); w.node_tree.nodes["Background"].inputs[1].default_value = 0.35
bpy.ops.mesh.primitive_plane_add(size=30); sol = bpy.context.active_object; sol.data.materials.append(Q.materiau("Sol", (0.32, 0.32, 0.33), 0.8, 0.3))
bpy.ops.mesh.primitive_plane_add(size=30, location=(0, 6, 0), rotation=(math.radians(90), 0, 0)); fond = bpy.context.active_object; fond.data.materials.append(Q.materiau("Fond", (0.10, 0.10, 0.11), 0.9, 0.2))
def lum(nom, typ, e, loc, rot, taille=1.0):
    l = bpy.data.objects.new(nom, bpy.data.lights.new(nom, typ)); l.data.energy = e; l.location = loc; l.rotation_euler = [math.radians(a) for a in rot]
    if typ == "AREA": l.data.size = taille
    sc.collection.objects.link(l)
H = max((o.matrix_world @ v.co).z for o in sc.objects if o.type == "MESH" and o not in (sol, fond) for v in o.data.vertices)
lum("Cle", "AREA", 450 * H, (-2.2 * H, -2.4 * H, 2.4 * H), (55, 0, -40), 2.5 * H); lum("Contre", "AREA", 300 * H, (2.0 * H, 1.8 * H, 2.2 * H), (-55, 0, 140), 2 * H)
lum("Remplir", "AREA", 120 * H, (2.4 * H, -2.0 * H, 1.2 * H), (70, 0, 50), 3 * H)
cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam")); sc.collection.objects.link(cam); sc.camera = cam
def viser(pos, cible, lens):
    cam.location = pos; cam.rotation_euler = (Vector(cible) - Vector(pos)).to_track_quat("-Z", "Y").to_euler(); cam.data.lens = lens
def poser(nom, image):
    arm.animation_data.action = acts[nom]
    if hasattr(arm.animation_data, "action_slot") and acts[nom].slots: arm.animation_data.action_slot = acts[nom].slots[0]
    sc.frame_set(image)
yt = Q.os_seg(arm, "Head")[0].z if False else None
for v in vues:
    pose = {"course": ("course", 6), "saut": ("saut_air", 20), "visee": ("visee", 10), "joie": ("joie", 8)}.get(v, ("repos", 0))
    poser(*pose); bpy.context.view_layer.update()
    tete = (arm.matrix_world @ arm.pose.bones["Head"].head)
    d = 3.2 * H
    if v == "visage": viser(tete + Vector((-0.10 * H, -0.95 * H, 0.03 * H)), tete + Vector((0, 0, 0.04 * H)), 85)
    else:
        a = {"face": 0, "troisquart": -35, "profil": -90, "dos": 180, "course": -50, "saut": -40, "visee": -30, "joie": -20}[v]
        r = math.radians(a); viser((math.sin(r) * d, -math.cos(r) * d, 0.62 * H), (0, 0, 0.50 * H), 55)
    sc.render.filepath = os.path.join(dos, f"{heros}-{v}.png"); bpy.ops.render.render(write_still=True)
    print("RENDU", sc.render.filepath)
