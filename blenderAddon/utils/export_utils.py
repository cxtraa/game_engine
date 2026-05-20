import bpy
import json
import os

def quatToList(q):
    """Convert quaternion to list [w, x, y, z]"""
    return [q.w, q.x, q.y, q.z]

def export_scene_to_json(filepath):
    """Export scene data to JSON file"""
    scene_objects = []

    for obj in bpy.data.objects:
        if obj.get("base_type") != "object":
            continue
        
        obj_entry = {
            "name": obj.name,
            "transform": {
                "position": [obj.location.x, obj.location.y, obj.location.z],
                "rotation": quatToList(obj.rotation_quaternion),
                "scale": [obj.scale.x, obj.scale.y, obj.scale.z]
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
                    "scale": [child.scale.x, child.scale.y, child.scale.z]
                }
            }

            if component_type == "camera":
                camera_type = child.get("camera_type")
                comp_entry["camera_type"] = camera_type
                comp_entry["near"] = float(child.get("near", 0.1))
                comp_entry["far"] = float(child.get("far", 1000.0))
                comp_entry["zoom"] = float(child.get("zoom", 1.0))
                
                if camera_type == "third_person":
                    comp_entry["radius"] = float(child.get("radius", 5.0))

            elif component_type == "model":
                comp_entry["model_path"] = child.get("model_path", "")

            elif component_type == "collider":
                collider_type = child.get("collider_type")
                comp_entry["collider_type"] = collider_type

                if collider_type == "sphere":
                    comp_entry["radius"] = float(child.get("radius", 1.0))

                elif collider_type == "capsule":
                    comp_entry["radius"] = float(child.get("radius", 0.5))
                    comp_entry["height"] = float(child.get("height", 2.0))

                elif collider_type == "box":
                    comp_entry["l_x"] = float(child.get("l_x", 1.0))
                    comp_entry["l_y"] = float(child.get("l_y", 1.0))
                    comp_entry["l_z"] = float(child.get("l_z", 1.0))

            obj_entry["components"].append(comp_entry)

        scene_objects.append(obj_entry)

    # Write JSON
    export_dir = os.path.dirname(filepath)
    os.makedirs(export_dir, exist_ok=True)

    with open(filepath, "w", encoding="utf-8") as f:
        json.dump(scene_objects, f, indent=4)
    
    return filepath
