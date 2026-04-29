#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include "Matrix4.h"
#include "Vec3.h"
#include "Mesh.h"
#include "Rotation.h"
#include "Scaling.h"
#include "Translation.h"
#include <vector>


class Transformation {
public:
    static Matrix4 createTranslationMatrix(double tx, double ty, double tz);
    static Matrix4 createScalingMatrix(double sx, double sy, double sz);
    static Matrix4 createRotationMatrix(double angle, double ux, double uy, double uz);
    static Matrix4 applyTransformations(Mesh& mesh, const std::vector<Translation*>& translations, const std::vector<Scaling*>& scalings, const std::vector<Rotation*>& rotations);
};

#endif // TRANSFORMATION_H
