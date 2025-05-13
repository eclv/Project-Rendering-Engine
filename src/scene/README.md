# Scene Tree Hierarchy

This project defines a scene tree system used for rendering and object management.
Below is the class hierarchy and their principal members.

    Instance
    ├─ Scene
    ├─ Light
    │  └─ DirectionalLight
    └─ Object
       ├─ Camera
       └─ Mesh
          └─ Cube

Notes:
- All scene elements inherit from `Instance`.
- `Scene` is the root node of the graph and overrides `set_parent` to disallow setting a parent.
- `Camera` defines view and projection logic.
- `Mesh` contains vertex data and OpenGL buffers.
- `Object` is a lightweight spatial entity with a transform.
