import bpy
import math

def create_wireframe_mesh(name, verts, edges):
    """Create a wireframe mesh from vertices and edges"""
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, edges, [])
    mesh.update()
    return mesh

def create_sphere_wireframe(radius, segments=64, num_circles=8):
    """Create sphere wireframe vertices and edges"""
    verts = []
    edges = []

    for cIdx in range(num_circles):
        alpha = (2 * math.pi / num_circles) * cIdx
        for i in range(segments):
            theta = i * 2 * math.pi / segments
            x = radius * math.cos(theta) * math.sin(alpha)
            y = radius * math.sin(theta) * math.sin(alpha)
            z = radius * math.cos(alpha)
            verts.append((x, y, z))
            edges.append((cIdx * segments + i, cIdx * segments + (i + 1) % segments))
    
    return verts, edges

def create_capsule_wireframe(radius, height, segments=32):
    """Create capsule wireframe vertices and edges"""
    verts = []
    edges = []
    
    half_height = height / 2
    
    # Middle circle at equator
    for i in range(segments):
        theta = i * 2 * math.pi / segments
        x = radius * math.cos(theta)
        y = radius * math.sin(theta)
        z = 0
        verts.append((x, y, z))
        edges.append((i, (i + 1) % segments))
    
    # Top circle at cylinder top
    offset = len(verts)
    for i in range(segments):
        theta = i * 2 * math.pi / segments
        x = radius * math.cos(theta)
        y = radius * math.sin(theta)
        z = half_height
        verts.append((x, y, z))
        edges.append((offset + i, offset + (i + 1) % segments))
    
    # Bottom circle at cylinder bottom
    offset = len(verts)
    for i in range(segments):
        theta = i * 2 * math.pi / segments
        x = radius * math.cos(theta)
        y = radius * math.sin(theta)
        z = -half_height
        verts.append((x, y, z))
        edges.append((offset + i, offset + (i + 1) % segments))
    
    # Top hemisphere arcs (4 arcs at different angles)
    num_arcs = 4
    for arc_idx in range(num_arcs):
        angle = arc_idx * math.pi / num_arcs
        offset = len(verts)
        for i in range(segments // 2 + 1):
            phi = i * math.pi / (segments // 2)
            x = radius * math.cos(phi) * math.cos(angle)
            y = radius * math.cos(phi) * math.sin(angle)
            z = half_height + radius * math.sin(phi)
            verts.append((x, y, z))
            if i > 0:
                edges.append((offset + i - 1, offset + i))
    
    # Bottom hemisphere arcs (4 arcs at different angles)
    for arc_idx in range(num_arcs):
        angle = arc_idx * math.pi / num_arcs
        offset = len(verts)
        for i in range(segments // 2 + 1):
            phi = i * math.pi / (segments // 2)
            x = radius * math.cos(phi) * math.cos(angle)
            y = radius * math.cos(phi) * math.sin(angle)
            z = -half_height - radius * math.sin(phi)
            verts.append((x, y, z))
            if i > 0:
                edges.append((offset + i - 1, offset + i))
    
    # Vertical lines connecting top and bottom
    num_vertical = 8
    for i in range(num_vertical):
        theta = i * 2 * math.pi / num_vertical
        x = radius * math.cos(theta)
        y = radius * math.sin(theta)
        idx = len(verts)
        verts.append((x, y, half_height))
        verts.append((x, y, -half_height))
        edges.append((idx, idx + 1))
    
    return verts, edges

def create_box_wireframe(l_x, l_y, l_z):
    """Create box wireframe vertices and edges"""
    hx, hy, hz = l_x / 2, l_y / 2, l_z / 2
    
    verts = [
        (-hx, -hy, -hz), (hx, -hy, -hz), (hx, hy, -hz), (-hx, hy, -hz),
        (-hx, -hy, hz), (hx, -hy, hz), (hx, hy, hz), (-hx, hy, hz),
    ]
    
    edges = [
        (0, 1), (1, 2), (2, 3), (3, 0),  # Bottom face
        (4, 5), (5, 6), (6, 7), (7, 4),  # Top face
        (0, 4), (1, 5), (2, 6), (3, 7),  # Vertical edges
    ]
    
    return verts, edges

def update_collider_wireframe(obj):
    """Update the wireframe mesh of a collider based on its properties"""
    collider_type = obj.get("collider_type")
    
    if not collider_type:
        return
    
    # Use property group values (with fallback to custom properties)
    props = obj.collider_props
    
    if collider_type == "sphere":
        radius = props.radius if props.radius > 0 else obj.get("radius", 1.0)
        verts, edges = create_sphere_wireframe(radius)
        # Sync custom property
        obj["radius"] = radius
    elif collider_type == "capsule":
        radius = props.radius if props.radius > 0 else obj.get("radius", 0.5)
        height = props.height if props.height > 0 else obj.get("height", 2.0)
        verts, edges = create_capsule_wireframe(radius, height)
        # Sync custom properties
        obj["radius"] = radius
        obj["height"] = height
    elif collider_type == "box":
        l_x = props.l_x if props.l_x > 0 else obj.get("l_x", 1.0)
        l_y = props.l_y if props.l_y > 0 else obj.get("l_y", 1.0)
        l_z = props.l_z if props.l_z > 0 else obj.get("l_z", 1.0)
        verts, edges = create_box_wireframe(l_x, l_y, l_z)
        # Sync custom properties
        obj["l_x"] = l_x
        obj["l_y"] = l_y
        obj["l_z"] = l_z
    else:
        return
    
    # Update mesh
    mesh = obj.data
    mesh.clear_geometry()
    mesh.from_pydata(verts, edges, [])
    mesh.update()