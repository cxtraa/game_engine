import bpy

class OBJECT_OT_add_game_object(bpy.types.Operator):
    """Add a Game Object"""
    bl_idname = "object.add_game_object"
    bl_label = "Add Game Object"
    bl_options = {'REGISTER', 'UNDO'}

    def execute(self, context):
        # Create an empty object
        obj = bpy.data.objects.new("GameObject", None)
        obj["base_type"] = "object"
        
        context.collection.objects.link(obj)
        obj.location = context.scene.cursor.location
        
        # Select the new object
        bpy.ops.object.select_all(action='DESELECT')
        obj.select_set(True)
        context.view_layer.objects.active = obj
        
        return {'FINISHED'}

classes = (
    OBJECT_OT_add_game_object,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
