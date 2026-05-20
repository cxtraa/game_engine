import bpy
import os
from bpy.props import StringProperty

class OBJECT_OT_add_model_component(bpy.types.Operator):
    """Add a Model Component"""
    bl_idname = "object.add_model_component"
    bl_label = "Model Component"
    bl_options = {'REGISTER', 'UNDO'}

    filepath: StringProperty(
        name="Model Path",
        description="Path to model file (GLTF/GLB/FBX)",
        subtype='FILE_PATH'
    )

    def execute(self, context):
        # Create empty as placeholder
        obj = bpy.data.objects.new("ModelComponent", None)
        obj["base_type"] = "component"
        obj["component_type"] = "model"
        obj["model_path"] = self.filepath if self.filepath else ""
        
        context.collection.objects.link(obj)
        obj.location = context.scene.cursor.location
        obj.empty_display_type = 'CUBE'
        
        # If filepath is provided, try to import
        if self.filepath and os.path.exists(self.filepath):
            ext = os.path.splitext(self.filepath)[1].lower()
            try:
                if ext in ['.gltf', '.glb']:
                    bpy.ops.import_scene.gltf(filepath=self.filepath)
                elif ext == '.fbx':
                    bpy.ops.import_scene.fbx(filepath=self.filepath)
                
                # Parent imported objects to this component
                for imported_obj in context.selected_objects:
                    if imported_obj != obj:
                        imported_obj.parent = obj
            except Exception as e:
                self.report({'WARNING'}, f"Could not import model: {e}")
        
        bpy.ops.object.select_all(action='DESELECT')
        obj.select_set(True)
        context.view_layer.objects.active = obj
        
        return {'FINISHED'}

    def invoke(self, context, event):
        context.window_manager.fileselect_add(self)
        return {'RUNNING_MODAL'}

classes = (
    OBJECT_OT_add_model_component,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
