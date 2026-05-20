import bpy

class VIEW3D_PT_game_engine_panel(bpy.types.Panel):
    """Game Engine Tools Panel"""
    bl_label = "Game Engine Tools"
    bl_idname = "VIEW3D_PT_game_engine_panel"
    bl_space_type = 'VIEW_3D'
    bl_region_type = 'UI'
    bl_category = 'Game Engine'

    def draw(self, context):
        layout = self.layout
        
        # Export button
        layout.operator("object.export_scene_json", text="Export Scene JSON", icon='EXPORT')
        
        layout.separator()
        
        # Quick add buttons
        layout.label(text="Quick Add:")
        layout.operator("object.add_game_object", text="Game Object", icon='OBJECT_DATA')
        
        layout.separator()
        layout.label(text="Components:")
        layout.operator("object.add_first_person_camera", text="First Person Camera", icon='CAMERA_DATA')
        layout.operator("object.add_third_person_camera", text="Third Person Camera", icon='CAMERA_DATA')
        layout.operator("object.add_sphere_collider", text="Sphere Collider", icon='MESH_UVSPHERE')
        layout.operator("object.add_capsule_collider", text="Capsule Collider", icon='MESH_CAPSULE')
        layout.operator("object.add_box_collider", text="Box Collider", icon='MESH_CUBE')
        layout.operator("object.add_model_component", text="Model Component", icon='MESH_DATA')
        
        # Show properties for selected object
        obj = context.active_object
        if obj and obj.get("base_type"):
            layout.separator()
            layout.label(text=f"Selected: {obj.name}")
            layout.label(text=f"Type: {obj.get('base_type')}")
            
            if obj.get("component_type"):
                layout.label(text=f"Component: {obj.get('component_type')}")
                
                # Show collider properties
                if obj.get("component_type") == "collider":
                    box = layout.box()
                    box.label(text="Collider Properties:")
                    
                    collider_type = obj.get("collider_type")
                    if collider_type == "sphere":
                        box.prop(obj.collider_props, "radius", text="Radius")
                    elif collider_type == "capsule":
                        box.prop(obj.collider_props, "radius", text="Radius")
                        box.prop(obj.collider_props, "height", text="Height")
                    elif collider_type == "box":
                        box.prop(obj.collider_props, "l_x", text="Length X")
                        box.prop(obj.collider_props, "l_y", text="Length Y")
                        box.prop(obj.collider_props, "l_z", text="Length Z")

classes = (
    VIEW3D_PT_game_engine_panel,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
