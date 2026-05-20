import bpy
import json
import os
from mathutils import Matrix
import math

SCENE_NAME = "main_scene"
ROOT = r"C:\Users\moosa\OneDrive\Documents\windows_dev\game_engine_revamped\scenes"
EXPORT_ROOT = os.path.join(ROOT, SCENE_NAME)
JSON_PATH   = os.path.join(EXPORT_ROOT, "scene.json")

def quatToList(q):
    return [q.w, q.x, q.y, q.z]

def select_hierarchy(root):
    root.select_set(True)
    for c in root.children:
        select_hierarchy(c)

scene_objects = []

for obj in bpy.data.objects:

    if obj.get("base_type") != "object":
        continue
    
    obj_entry = {
        "name": obj.name,
        "transform": {
            "position": [obj.location.x, obj.location.y, obj.location.z],
            "rotation": quatToList(obj.rotation_quaternion),
            "scale" : [obj.scale.x, obj.scale.y, obj.scale.z]
        },
        "components": []
    }

    for child in obj.children:

        if child.get("base_type") != "component":
            continue

        component_type = child.get("component_type")

        comp_entry = {
            "name": child.name,
            "component_type": component_type,
            "transform": {
                "position": [child.location.x, child.location.y, child.location.z],
                "rotation": quatToList(child.rotation_quaternion),
                "scale" : [child.scale.x, child.scale.y, child.scale.z]
            }
        }

        if component_type == "model":
            comp_entry["model_path"] = child.get("model_path")

        elif component_type == "collider":
            collider_type = child.get("collider_type")
            comp_entry["collider_type"] = collider_type

            if collider_type == "sphere":
                comp_entry["radius"] = float(child["radius"])

            elif collider_type == "capsule":
                comp_entry["radius"] = float(child["radius"])
                comp_entry["height"] = float(child["height"])

            elif collider_type == "box":
                comp_entry["l_x"] = float(child["l_x"])
                comp_entry["l_y"] = float(child["l_y"])
                comp_entry["l_z"] = float(child["l_z"])

        obj_entry["components"].append(comp_entry)

    scene_objects.append(obj_entry)

os.makedirs(EXPORT_ROOT, exist_ok=True)

with open(JSON_PATH, "w", encoding="utf-8") as f:
    json.dump(scene_objects, f, indent=4)

print(f"Export complete:\n{JSON_PATH}")