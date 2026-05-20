bl_info = {
    "name": "Game Engine Scene Builder",
    "author": "Moosa Saghir",
    "version": (1, 0, 0),
    "blender": (3, 0, 0),
    "location": "View3D > Add > Object/Component",
    "description": "Create game engine objects and components with JSON export",
    "category": "Object",
}

import bpy

from . import properties
from . import operators
from . import ui

modules = (
    properties,
    operators,
    ui,
)

def register():
    for module in modules:
        module.register()

def unregister():
    for module in reversed(modules):
        module.unregister()

if __name__ == "__main__":
    register()
