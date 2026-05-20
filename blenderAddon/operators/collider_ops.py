import bpy
from bpy.props import FloatProperty
from ..utils.wireframe import (
    create_sphere_wireframe,
    create_capsule_wireframe,
    create_box_wireframe,
    create_wireframe_mesh,
    update_collider_wireframe,
)

def update_collider_property(self, context):
    """Callback when collider property changes"""
    update_collider_wireframe(self)

class OBJECT_OT_add_sphere_collider(bpy.types.Operator):
    """Add a Sphere Collider Component"""
    bl_idname = "object.add_sphere_collider"
    bl_label = "Sphere Collider"
    bl_options = {'REGISTER', 'UNDO'}

    radius: FloatProperty(
        name="Radius",
        default=1.0,
        min=0.01,
        update=update_collider_property,
    )

    def execute(self, context):
        # Create wireframe mesh
        verts, edges = create_sphere_wireframe(self.radius)
        mesh = create_wireframe_mesh("SphereCollider", verts, edges)
        
        obj = bpy.data.objects.new("SphereCollider", mesh)
        obj["base_type"] = "component"
        obj["component_type"] = "collider"
        obj["collider_type"] = "sphere"
        obj["radius"] = self.radius
        
        # Set property group values
        obj.collider_props.radius = self.radius
        
        context.collection.objects.link(obj)
        obj.location = context.scene.cursor.location
        obj.display_type = 'WIRE'
        
        bpy.ops.object.select_all(action='DESELECT')
        obj.select_set(True)
        context.view_layer.objects.active = obj
        
        return {'FINISHED'}

class OBJECT_OT_add_capsule_collider(bpy.types.Operator):
    """Add a Capsule Collider Component"""
    bl_idname = "object.add_capsule_collider"
    bl_label = "Capsule Collider"
    bl_options = {'REGISTER', 'UNDO'}

    radius: FloatProperty(name="Radius", default=0.5, min=0.01, update=update_collider_property)
    height: FloatProperty(name="Height", default=2.0, min=0.01, update=update_collider_property)

    def execute(self, context):
        # Create wireframe mesh
        verts, edges = create_capsule_wireframe(self.radius, self.height)
        mesh = create_wireframe_mesh("CapsuleCollider", verts, edges)
        
        obj = bpy.data.objects.new("CapsuleCollider", mesh)
        obj["base_type"] = "component"
        obj["component_type"] = "collider"
        obj["collider_type"] = "capsule"
        obj["radius"] = self.radius
        obj["height"] = self.height
        
        # Set property group values
        obj.collider_props.radius = self.radius
        obj.collider_props.height = self.height
        
        context.collection.objects.link(obj)
        obj.location = context.scene.cursor.location
        obj.display_type = 'WIRE'
        
        bpy.ops.object.select_all(action='DESELECT')
        obj.select_set(True)
        context.view_layer.objects.active = obj
        
        return {'FINISHED'}

class OBJECT_OT_add_box_collider(bpy.types.Operator):
    """Add a Box Collider Component"""
    bl_idname = "object.add_box_collider"
    bl_label = "Box Collider"
    bl_options = {'REGISTER', 'UNDO'}

    l_x: FloatProperty(name="Length X", default=1.0, min=0.01, update=update_collider_property)
    l_y: FloatProperty(name="Length Y", default=1.0, min=0.01, update=update_collider_property)
    l_z: FloatProperty(name="Length Z", default=1.0, min=0.01, update=update_collider_property)

    def execute(self, context):
        # Create wireframe mesh
        verts, edges = create_box_wireframe(self.l_x, self.l_y, self.l_z)
        mesh = create_wireframe_mesh("BoxCollider", verts, edges)
        
        obj = bpy.data.objects.new("BoxCollider", mesh)
        obj["base_type"] = "component"
        obj["component_type"] = "collider"
        obj["collider_type"] = "box"
        obj["l_x"] = self.l_x
        obj["l_y"] = self.l_y
        obj["l_z"] = self.l_z
        
        # Set property group values
        obj.collider_props.l_x = self.l_x
        obj.collider_props.l_y = self.l_y
        obj.collider_props.l_z = self.l_z
        
        context.collection.objects.link(obj)
        obj.location = context.scene.cursor.location
        obj.display_type = 'WIRE'
        
        bpy.ops.object.select_all(action='DESELECT')
        obj.select_set(True)
        context.view_layer.objects.active = obj
        
        return {'FINISHED'}

class OBJECT_OT_update_collider_wireframe(bpy.types.Operator):
    """Update Collider Wireframe"""
    bl_idname = "object.update_collider_wireframe"
    bl_label = "Update Collider Wireframe"
    bl_options = {'REGISTER', 'UNDO'}

    def execute(self, context):
        obj = context.active_object
        if obj and obj.get("component_type") == "collider":
            update_collider_wireframe(obj)
            self.report({'INFO'}, "Wireframe updated")
        else:
            self.report({'WARNING'}, "Select a collider component")
        return {'FINISHED'}

classes = (
    OBJECT_OT_add_sphere_collider,
    OBJECT_OT_add_capsule_collider,
    OBJECT_OT_add_box_collider,
    OBJECT_OT_update_collider_wireframe,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)

def unregister():
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)