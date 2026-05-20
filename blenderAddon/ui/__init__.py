import bpy

from . import panels
from . import menus

modules = (
    panels,
    menus,
)

def register():
    for module in modules:
        module.register()

def unregister():
    for module in reversed(modules):
        module.unregister()
