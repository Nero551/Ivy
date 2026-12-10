# Ivy Development Log

A chronological record of Ivy's weekly progress. Entries reflect what I worked on each week, so topics may span graphics, engine architecture, and mathematics.

---

### Week 01 · June 26 – July 2

- Vectors
- Shaders
- First triangle
- EBOs, VBOs, and VAOs
- Vertex color data

![Colored quad](Screenshots/ColoredQuad.png)

---

### Week 02 · July 3–9

- Shader class
- Textures and texture class
- UV / texture coordinates
- Mipmaps
- Texture filtering
- Transformations
- Matrices
- Coordinate systems

![Textured quad](Screenshots/TexturedQuad.png)

---

### Week 03 · July 10–16

- Complete architecture redesign
- ECS-style framework
- Camera
- Look-at matrix
- Arbitrary-axis rotation
- Input

![3D cube](Screenshots/3DCube.png)

---

### Week 04 · July 17–23

- Ambient, diffuse, and specular lighting
- Normals and normal matrix
- Light entity
- Material properties
- Emission
- Diffuse, specular, and emission maps
- Unit tests
- Directional lights, point lights, and spotlights
- hierarchy (entities can have child entities)
- Multiple lights
- Event bus

![Cube](Screenshots/MaybeACube.png)

---

### Week 05 · July 24–30

- Shader `#include` preprocessing
- Parent-child transform relationships

![Backpack](Screenshots/Backpack.png)

---

### Week 06 · July 31 – August 6

- calculus 1 derivatives

---

### Week 07 · August 7–13

- Added Doxygen documentation
- calculus 1 limits

---

### Week 08 · August 14–20

- calculus 1 integration

---

### Week 09 · August 21–28

- Complex arithmetic
- Quaternion arithmetic and rotation conversions
- Depth, stencil, and blending configurations per material
- Per-mesh face-culling configuration
- Redesigned texture system
- Framebuffers and renderbuffers
- Cubemaps
- Uniform buffers

![Post-processed cube](Screenshots/Post-ProccesedCube.png)

---

### Week 10 · August 29 – September 4

- Geometry shaders
- Instancing
- MSAA (multisample anti-aliasing)
- DSA (Direct State Access)

![4D projection — 10k entities](Screenshots/4DProjection.png)

---

### Week 11 · September 5–11

- Performance optimizations: CPU handles approximately 370k entities at 60 FPS

---

### Week 12 · September 12–18

- Compile-time dimensional analysis

---

### Week 13 · September 19–26

- Generic matrices and vectors

---

### Week 14 · September 26 – October 3

- Infinite and finite sets

---

### Week 15 · October 3–10

- Linear system of equations solver
- xmake build system

---

### Week 16 · October 11–18

- Core framework redesign & cleanup
- Learned move/copy semantics & constructors.
- made separate 2D and 3D systems

---

### Week 17 · October 19–26

- made all project deps static libs
- ODE vector fields

---

### Week 18 · October 27 – November 3

- ODEs solver via explicit euler
- ODE colored vector fields
- inverse functions via Newton's method
- math-tuple for representing multi-variable outputs/members

![Dampened Spring Vector Field ](Screenshots/DampenedSpringField.png)

---

### Week 19 · November 4–11

- switched to an archetype-style ECS
- optimizations: engine can handle 700k entities at 40 FPS on release build.
- added google benchmark & gtests.
- runtime reflection

---

### Week 20 · November 12–19

- multi-threading prototype
- architecture redesign

---

### Week 21 · November 20–27

- partial & directional derivatives, grad, div, curl, laplacian, jacobian, curvature, hessian.

---

### Week 22 · November 28 – December 5

- switched components from inheritance-based to template-based
- scalar valued line integral
- vector valued line integral

---

### Week 23 · December 6 – December 13
