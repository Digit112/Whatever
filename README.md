# Whatever

This time for real.

## Geometry

The Geometry namespace houses all abstract geometric shapes and calculations and includes utilities in 2, 3, and 4 dimensions.

The Geometry library honors a strong semantic difference between a *point* and a *vector*. The difference of two points is a vector, and a vector can act to translate or scale a point (or other geometric entity). Explicit casting between points and vectors is available but is discouraged.

Explicit casts also exist between Vector2's and Complex numbers as well as between Vector4's and Quaternions. The Complex and Quaternion classes inherit from Point2 and Point4, therefore interconversion between these types is implicit.

You can translate any entity by adding or subtracting a vector. You can scale any entity by multiplying or dividing by a vector, or by a scalar for axis-independent scaling. translate() and scale() methods exist for in-place modification. For rotation, use the rotate() methods.

#### Utilities

In addition to Vector2/3/4, Point2/3/4, Complex, and Quaternion, this library also supplies Ray2/3/4, AARect2/3/4, Rect2/3, and Ball2/3/4

#### Idiosyncrasies

Default initialization of all types sets all fields to NAN.

Coordinates are right-handed and use column vectors.

## Topology

The Topology namespace includes all utilities for mesh representation and manipulation.

Vertices are ordered counter-clockwise, so if you curl your right-hand fingers through vertices a -> b -> c, your thumb points in the direction of the face's normal.

## World



## Reference

### Geometric Reference

Matrix-multiplication operates on a pair of matrices with the left matrix having the same number of columns as the right matrix does rows. **Each row of the left matrix is multiplied by each column of the right matrix.**

A pair of 3x3 transformation matrices are composed through multiplication. The product matrix represents the application of the **right-matrix's transformation followed by the left-matrix's transformation**.

A translation cannot be encoded in a 3x3 transformation matrix as it is not a linear transformation. We add an additional column for a 4x3 matrix but must also add an additional row in order to allow the matrices to be multiplied together.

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

### Namespaces

| Namespace | Identifier | Description                                               |
| --------- | ---------- | --------------------------------------------------------- |
| Whatever  | we         | Root Namespace                                            |
| Color     | col        | Color Storage & Conversion                                |
| Geometry  | geo        | Vectors, Points, Abstract Shapes                          |
| Topology  | top        | Faces, Edges, Meshes, Ray-Tracing Acceleration Structures |
| World     | wor        | Objects, Models, Lights, Camera                           |
| Rendering | rend       | Rending functions and kernels                             |