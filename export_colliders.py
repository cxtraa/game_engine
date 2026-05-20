import bpy
import json
from mathutils import Matrix

ROT_X_NEG_90 = Matrix.Rotation(-1.57079632679, 4, 'X')

def blender_to_y_up_pos(v):
    return [v.x, v.z, -v.y]

def blender_to_y_up_rot(obj):
    rot = obj.rotation_euler.to_matrix().to_4x4()
    rot = ROT_X_NEG_90 @ rot
    e = rot.to_euler()
    return [e.x, e.y, e.z]

colliders = []

for obj in bpy.data.objects:
    if obj.get("type") not in ["capsule", "box", "sphere"]:
        continue
    collider = {
        "name": obj.name,
        "type": obj.get("type"),
        "position": blender_to_y_up_pos(obj.location),
        "rotation": blender_to_y_up_rot(obj)
    }
    if obj.get("type") == "capsule":
        collider["radius"] = float(obj["radius"])
        collider["height"] = float(obj["height"])
    elif obj.get("type") == "sphere":
        collider["radius"] = float(obj["radius"])
    elif obj.get("type") == "box":
        collider["l_x"] = float(obj["l_x"])
        collider["l_y"] = float(obj["l_y"])
        collider["l_z"] = float(obj["l_z"])
    colliders.append(collider)
        
with open(bpy.path.abspath("//colliders.json"), "w") as f:
    json.dump(colliders, f, indent=4)
    
print("Exported all colliders successfully!")
