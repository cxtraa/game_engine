import bpy

def menu_func_add_object(self, context):
    self.layout.separator()
    self.layout.operator("object.add_game_object", icon='OBJECT_DATA')

def menu_func_add_camera(self, context):
    self.layout.separator()
    self.layout.label(text="Game Engine Cameras:")
    self.layout.operator("object.add_first_person_camera", icon='CAMERA_DATA')
    self.layout.operator("object.add_third_person_camera", icon='CAMERA_DATA')

def menu_func_add_collider(self, context):
    self.layout.separator()
    self.layout.label(text="Game Engine Colliders:")
    self.layout.operator("object.add_sphere_collider", icon='MESH_UVSPHERE')
    self.layout.operator("object.add_capsule_collider", icon='MESH_CAPSULE')
    self.layout.operator("object.add_box_collider", icon='MESH_CUBE')

def menu_func_add_model(self, context):
    self.layout.separator()
    self.layout.operator("object.add_model_component", icon='MESH_DATA')

def register():
    bpy.types.VIEW3D_MT_add.append(menu_func_add_object)
    bpy.types.VIEW3D_MT_camera_add.append(menu_func_add_camera)
    bpy.types.VIEW3D_MT_mesh_add.append(menu_func_add_collider)
    bpy.types.VIEW3D_MT_mesh_add.append(menu_func_add_model)

def unregister():
    bpy.types.VIEW3D_MT_add.remove(menu_func_add_object)
    bpy.types.VIEW3D_MT_camera_add.remove(menu_func_add_camera)
    bpy.types.VIEW3D_MT_mesh_add.remove(menu_func_add_collider)
    bpy.types.VIEW3D_MT_mesh_add.remove(menu_func_add_model)
