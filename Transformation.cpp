#include "Transformation.h"
#include "Helpers.h"
#include <cmath>

Matrix4 Transformation::createTranslationMatrix(double tx, double ty, double tz) {
    Matrix4 translationMatrix = getIdentityMatrix();
    translationMatrix.values[0][3] = tx;
    translationMatrix.values[1][3] = ty;
    translationMatrix.values[2][3] = tz;
    return translationMatrix;
}

Matrix4 Transformation::createScalingMatrix(double sx, double sy, double sz) {
    Matrix4 scalingMatrix = getIdentityMatrix();
    scalingMatrix.values[0][0] = sx;
    scalingMatrix.values[1][1] = sy;
    scalingMatrix.values[2][2] = sz;
    return scalingMatrix;
}



Matrix4 Transformation::createRotationMatrix(double angle, double ux, double uy, double uz) {

    Vec3 u = normalizeVec3(Vec3(ux, uy, uz));



    Vec3 v;
    double minComponent = std::fabs(u.x);
    if (std::fabs(u.y) < minComponent) {
        minComponent = std::fabs(u.y);
    }
    if (std::fabs(u.z) < minComponent) {
        minComponent = std::fabs(u.z);
    }

    if (minComponent == std::fabs(u.x)) {
        v = normalizeVec3(Vec3(0, -u.z, u.y));
    } else if (minComponent == std::fabs(u.y)) {
        v = normalizeVec3(Vec3(-u.z, 0, u.x));
    } else {
        v = normalizeVec3(Vec3(-u.y, u.x, 0));
    }


    Vec3 w = normalizeVec3(crossProductVec3(u, v));



    Matrix4 mInverse = getIdentityMatrix();
    mInverse.values[0][0] = u.x; mInverse.values[0][1] = v.x; mInverse.values[0][2] = w.x;
    mInverse.values[1][0] = u.y; mInverse.values[1][1] = v.y; mInverse.values[1][2] = w.y;
    mInverse.values[2][0] = u.z; mInverse.values[2][1] = v.z; mInverse.values[2][2] = w.z;

    Matrix4 m = getIdentityMatrix();
    m.values[0][0] = u.x; m.values[1][0] = v.x; m.values[2][0] = w.x;
    m.values[0][1] = u.y; m.values[1][1] = v.y; m.values[2][1] = w.y;
    m.values[0][2] = u.z; m.values[1][2] = v.z; m.values[2][2] = w.z;

    double radians = angle * M_PI / 180.0;
    Matrix4 rotationMatrixX = getIdentityMatrix();
    rotationMatrixX.values[1][1] = std::cos(radians); rotationMatrixX.values[1][2] = -std::sin(radians);
    rotationMatrixX.values[2][1] = std::sin(radians); rotationMatrixX.values[2][2] = std::cos(radians);

    Matrix4 mInverseMultRotation = multiplyMatrixWithMatrix(mInverse, rotationMatrixX);
    return multiplyMatrixWithMatrix(mInverseMultRotation, m);
}





Matrix4 Transformation::applyTransformations(Mesh& mesh, const std::vector<Translation*>& translations, const std::vector<Scaling*>& scalings, const std::vector<Rotation*>& rotations) {

    Matrix4 rtn = getIdentityMatrix();

    auto applyTransformation = [&](char type, int id) {
        switch (type) {
            case 't': {
                const Translation& t = *translations[id-1];
                rtn = multiplyMatrixWithMatrix(createTranslationMatrix(t.tx, t.ty, t.tz),rtn);
                break;
            }
            case 's': {
                const Scaling& s = *scalings[id-1];
                rtn = multiplyMatrixWithMatrix(createScalingMatrix(s.sx, s.sy, s.sz),rtn);
                break;
            }
            case 'r': {
                const Rotation& r = *rotations[id-1];
                rtn = multiplyMatrixWithMatrix(createRotationMatrix(r.angle, r.ux, r.uy, r.uz),rtn);
                break;
            }
        }
    };

    for (size_t i=0; i < mesh.transformationIds.size(); i++)
    {
        applyTransformation(mesh.transformationTypes[i], mesh.transformationIds[i]);
    }

    return rtn;
}





