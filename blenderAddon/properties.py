import bpy
from bpy.props import FloatProperty, StringProperty, PointerProperty, EnumProperty
from bpy.types import PropertyGroup

def update_sphere_collider(self, context):
    """Auto-update sphere collider"""
    obj = context.object
    if obj and obj.get("collider_type") == "sphere":
        obj["radius"] = self.radius
        from .utils.wireframe import update_collider_wireframe
        update_collider_wireframe(obj)

def update_capsule_collider(self, context):
    """Auto-update capsule collider"""
    obj = context.object
    if obj and obj.get("collider_type") == "capsule":
        obj["radius"] = self.radius
        obj["height"] = self.height
        from .utils.wireframe import update_collider_wireframe
        update_collider_wireframe(obj)

def update_box_collider(self, context):
    """Auto-update box collider"""
    obj = context.object
    if obj and obj.get("collider_type") == "box":
        obj["l_x"] = self.l_x
        obj["l_y"] = self.l_y
        obj["l_z"] = self.l_z
        from .utils.wireframe import update_collider_wireframe
        update_collider_wireframe(obj)

class ColliderProperties(PropertyGroup):
    """Properties for collider components"""
    
    # Sphere & Capsule share radius
    radius: FloatProperty(
        name="Radius",
        default=1.0,
        min=0.01,
        update=update_sphere_collider
    )
    
    # Capsule
    height: FloatProperty(
        name="Height",
        default=2.0,
        min=0.01,
        update=update_capsule_collider
    )
    
    # Box
    l_x: FloatProperty(
        name="Length X",
        default=1.0,
        min=0.01,
        update=update_box_collider
    )
    
    l_y: FloatProperty(
        name="Length Y",
        default=1.0,
        min=0.01,
        update=update_box_collider
    )
    
    l_z: FloatProperty(
        name="Length Z",
        default=1.0,
        min=0.01,
        update=update_box_collider
    )

classes = (
    ColliderProperties,
)

def register():
    for cls in classes:
        bpy.utils.register_class(cls)
    
    # Register property group on Object type
    bpy.types.Object.collider_props = PointerProperty(type=ColliderProperties)

def unregister():
    # Remove property group
    del bpy.types.Object.collider_props
    
    for cls in reversed(classes):
        bpy.utils.unregister_class(cls)
