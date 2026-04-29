#ifndef VIEWPROJECTION_H
#define VIEWPROJECTION_H

#include "Matrix4.h"
#include "Vec3.h"
#include "Camera.h"

class ViewProjection {
public:

    static Matrix4 createViewMatrix(const Camera& camera);
    static Matrix4 createOrthographicProjection(double l, double r, double b, double t, double n, double f);
    static Matrix4 createPerspectiveProjection(double l, double r, double b, double t, double n, double f);
    static Vec3 applyViewportTransformation(const Vec3& ndc, int nx, int ny);
    static Matrix4 createViewportMatrix(int horRes, int verRes);
};

#endif 
