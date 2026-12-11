# Whatever

This time for real.

### Compilation

C++23 is required. g++ 16 or greater is required for support. `-O3` produces a 3-4x speedup.

```
g++ -std=c++23 -Wno-comma-subscript -fmax-errors=2 -Wall -O3 main.cpp
```

### Video Production

The program outputs .ppm files which are a simplistic, uncompressed image format. The following settings ensure the video will play correctly on most platforms.

```
ffmpeg -framerate 24 -i out/%03d.ppm -c:v libx264 -crf 23 -pix_fmt yuv420p out.mp4 -y
```

## Architectural Generalities

The we::wor::Scene object consists of a hierarchical tree structure of Nodes, a polymorphic class with an Affine3 (A transformation matrix). The structure is similar to a Godot SceneTree except that all nodes must have a 3D transform and are not reference counted. Ownership returns to the caller when a node is removed from the tree.

Derived Node types currently include Camera, Light, and Model.

### Rendering Pipeline

The current rendering pipeline projects verts using a projection*view*model transformation matrix. Triangles are clipped in homogeneous clip space to produce a set of "shards" for which a bounding rectangle is generated in screen space. The pixels within the bounding box are the candidate fragments. Their barycentric coordinates are generated to determine their inclusion in the triangle and, if they are within the triangle, then the properties of the vertices are interpolated using the projected vertex's homogeneous coordinate to account for projection distortion

## Namespaces Overview

## Geometry

The Geometry namespace houses all abstract geometric shapes and calculations and includes utilities in 2, 3, and 4 dimensions.

The Geometry library honors a strong semantic difference between a *point* and a *vector*. The difference of two points is a vector, and a vector can act to translate or scale a point (or other geometric entity). Explicit casting between points and vectors is available but discouraged.

Explicit casts also exist between Vector2's and Complex numbers as well as between Vector4's and Quaternions. The Complex and Quaternion classes inherit from Point2 and Point4, therefore interconversion between these types is implicit.

You can translate any entity by adding or subtracting a vector. You can scale any entity by multiplying or dividing by a vector, or by a scalar for axis-independent scaling. All operations act about the global origin. Rotate with the rotate()/rotated() methods which accept an angle in 2D and an axis + angle in 3D.

#### Utilities

TODO: implement all in this section
In addition to Vector2/3/4, Point2/3/4, Complex, and Quaternion, this library also supplies Ray2/3/4, AARect2/3/4, Rect2/3, and Ball2/3/4.

If you prefer not to use the operator overloads, all classes provide translate()/translated() and scale()/scaled().

Note the present-tense variant performs the operation in-place and returns void while the past-tense produces a copy of the object with the transformation applied. These past-tense variants do accept r-value refs for perfect forwarding.

#### Idiosyncrasies

Default initialization of all types sets all fields to NAN.

Coordinates are right-handed and use column vectors.

## Topology

The Topology namespace includes all utilities for mesh representation and manipulation.

Vertices are ordered counter-clockwise, so if you curl your right-hand fingers through vertices a -> b -> c, your thumb points in the direction of the face's normal.

## World

The World namespace includes the Object class, which has a position, rotation and scale, from which the Camera, Light, and Model class derive.

## Rendering

## Reference

### Namespaces

| Namespace | Identifier | Description                                               |
| --------- | ---------- | --------------------------------------------------------- |
| Whatever  | we         | Root Namespace                                            |
| Color     | col        | Color Storage & Conversion                                |
| Geometry  | geo        | Vectors, Points, Abstract Shapes                          |
| Topology  | top        | Faces, Edges, Meshes, Ray-Tracing Acceleration Structures |
| World     | wor        | Objects, Models, Lights, Camera                           |
| Rendering | rend       | Rending functions and kernels                             |

### Coordinate System

3D coordinates are right-handed.

The cross product of +X and +Y is +Z.

| Axis | Direction |
| ---- | --------- |
| +X   | Right     |
| -X   | Left      |
| +Y   | Forward   |
| -Y   | Backward  |
| +Z   | Up        |
| -Z   | Down      |

### Standard Methods

See the below list of methods which are implemented as free functions.

| Name          | Returns                              |
| ------------- | ------------------------------------ |
| isnan         | True if input has any NAN components |
| distance      | Distance between points              |
| angle_between | Angle between vectors                |
| cross         | Cross product                        |
| dot           | Dot product                          |
| fabs          | Absolute value                       |

Any binary operator and binary-operator-like method will be implemented as a free function, as will any method which may need to be callable without appropriate namespace resolution via ADL (such as `fabs` and `isnan`).

### Rendering Pipeline Bullshit

#### Matrices

**Matrix Multiplication**: Each value in the product is the dot product of a row from the left operand and a column from the right operand.

**Determinant**: The determinant is a scalar property of a square matrix. In 2D, a 2x2 matrix represents an linear transformation (rotation, scale, shear, but not translation). The two columns provide the x and y axes (when using column vectors). The determinant of the matrix is the area of the paralellogram formed by these axes. This is calculated with the 2D cross product.

In 3D, the determinant is the volume of the parallelpiped formed by the three axis. In a transformation containing a reflection, the determinant is negative. Degenerate (non-invertible) transforms where the three axes become coplanar or colinear form a completely flat parallelepiped and have a determinate of 0. With column vectors x, y, and z, it is calculated as `dot(x, cross(y, z))` (the axes can appear in any order).

#### Rendering Pipeline

MVP = Model x View x Projection
TRS = Translation x Rotation x Scale

The TRS values on any object are combined into a **Model Matrix** and combined with the **View** and **Projection** Matrices (as shown above) to produces the transformation matrix which is applied once to each vertex in the scene. There is one MVP matrix for each object in the scene.

The Model matrix transforms an object from **Local Space** to **Global Space**. The View matrix represents the inverse of the camera's transformation matrix. It converts from **Global Space** to **View Space** where the camera is always at the origin looking in the direction of the positive y axis.

The Projection matrix converts from **View Space** into **Clip Space** where a fourth dimension is used to facilitate clipping without the possibility of a division by zero. This matrix in particular has a bottom row of (0, 1, 0, 0) which causes it to transform vertices into this 4D space, but you should simply understand that the vertex's fourth coordinate is just the y-value it had in view-space, before projection. We need that value to conduct clipping.

After clipping is performed, the final set of vertices undergo transformation to **Normalized Space** by dividing their positions by the *w* component. All vertices will be within the renderable range which is from (-1, 0, -1) to (1, 1, 1). The *y* axis is compressed to the range (0, 1) for better floating-point depth testing.

####

Count lines:
```
Get-ChildItem -Recurse -File | Where-Object { $_.Name -like "*.?pp" } | Get-Content | Measure-Object -Line
```
