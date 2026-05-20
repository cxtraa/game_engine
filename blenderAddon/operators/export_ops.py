import bpy
from bpy.props import StringProperty
from ..utils.export_utils import export_scene_to_json

class OBJECT_OT_export_scene_json(bpy.types.Operator):
    """Export Scene to JSON"""
    bl_idname = "object.export_scene_json"
    bl_label = "Export Scene JSON"
    bl_options = {'REGISTER', 'UNDO'}

    filepath: StringProperty(
        name="File Path",
        description="Export path for JSON file",
        subtype='FILE_PATH'
    )

    def execute(self, context):
        filepath = export_scene_to_json(self.filepath)
        self.report({'INFO'}, f"Export complete: {filepath}")
        print(f"Export complete:\n{filepath}")
        return {'FINISHED'}

    def invoke(self, context, event):
        self.filepath = "scene.json"
        context.window_manager.fileselect_add(self)
        return {'RUNNING_MODAL'}

classes = (
    OBJECT_OT_export_scene_json,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
