import bpy

class OBJECT_OT_add_first_person_camera(bpy.types.Operator):
    """Add a First Person Camera Component"""
    bl_idname = "object.add_first_person_camera"
    bl_label = "FirstPersonCamera"
    bl_options = {'REGISTER', 'UNDO'}

    def execute(self, context):
        # Create camera object
        camera_data = bpy.data.cameras.new("FirstPersonCamera")
        camera_obj = bpy.data.objects.new("FirstPersonCamera", camera_data)
        
        # Set custom properties
        camera_obj["base_type"] = "component"
        camera_obj["component_type"] = "camera"
        camera_obj["camera_type"] = "first_person"
        camera_obj["near"] = 0.1
        camera_obj["far"] = 1000.0
        camera_obj["zoom"] = 1.0
        
        context.collection.objects.link(camera_obj)
        camera_obj.location = context.scene.cursor.location
        
        # Select the new object
        bpy.ops.object.select_all(action='DESELECT')
        camera_obj.select_set(True)
        context.view_layer.objects.active = camera_obj
        
        return {'FINISHED'}

class OBJECT_OT_add_third_person_camera(bpy.types.Operator):
    """Add a Third Person Camera Component"""
    bl_idname = "object.add_third_person_camera"
    bl_label = "Third Person Camera"
    bl_options = {'REGISTER', 'UNDO'}

    def execute(self, context):
        # Create camera object
        camera_data = bpy.data.cameras.new("ThirdPersonCamera")
        camera_obj = bpy.data.objects.new("ThirdPersonCamera", camera_data)
        
        # Set custom properties
        camera_obj["base_type"] = "component"
        camera_obj["component_type"] = "camera"
        camera_obj["camera_type"] = "third_person"
        camera_obj["near"] = 0.1
        camera_obj["far"] = 1000.0
        camera_obj["zoom"] = 1.0
        camera_obj["radius"] = 5.0
        
        context.collection.objects.link(camera_obj)
        camera_obj.location = context.scene.cursor.location
        
        # Select the new object
        bpy.ops.object.select_all(action='DESELECT')
        camera_obj.select_set(True)
        context.view_layer.objects.active = camera_obj
        
        return {'FINISHED'}

classes = (
    OBJECT_OT_add_first_person_camera,
    OBJECT_OT_add_third_person_camera,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
