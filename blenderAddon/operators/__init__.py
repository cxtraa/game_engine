import bpy

from . import object_ops
from . import camera_ops
from . import collider_ops
from . import model_ops
from . import export_ops

modules = (
    object_ops,
    camera_ops,
    collider_ops,
    model_ops,
    export_ops,
)

def register():
    for module in modules:
        module.register()

def unregister():
    for module in reversed(modules):
        module.unregister()
