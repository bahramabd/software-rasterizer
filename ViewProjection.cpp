#include "ViewProjection.h"
#include "Helpers.h"
#include <cmath>


Matrix4 ViewProjection::createViewMatrix(const Camera& camera) {

    Matrix4 translationMatrix = getIdentityMatrix();
    translationMatrix.values[0][3] = -camera.position.x;
    translationMatrix.values[1][3] = -camera.position.y;
    translationMatrix.values[2][3] = -camera.position.z;

    Matrix4 rotationMatrix = getIdentityMatrix();
    rotationMatrix.values[0][0] = camera.u.x; rotationMatrix.values[0][1] = camera.u.y; rotationMatrix.values[0][2] = camera.u.z;
    rotationMatrix.values[1][0] = camera.v.x; rotationMatrix.values[1][1] = camera.v.y; rotationMatrix.values[1][2] = camera.v.z;
    rotationMatrix.values[2][0] = camera.w.x; rotationMatrix.values[2][1] = camera.w.y; rotationMatrix.values[2][2] = camera.w.z;


    return multiplyMatrixWithMatrix(rotationMatrix, translationMatrix);
}

Matrix4 ViewProjection::createOrthographicProjection(double l, double r, double b, double t, double n, double f) {
    Matrix4 orthoMatrix;

    orthoMatrix.values[0][0] = 2.0 / (r-l);
    orthoMatrix.values[0][3] = -(r+l) / (r-l);

    orthoMatrix.values[1][1] = 2.0 / (t-b);
    orthoMatrix.values[1][3] = -(t+b) / (t-b);

    orthoMatrix.values[2][2] = -2.0 / (f-n);
    orthoMatrix.values[2][3] = -(f+n) / (f-n);

    orthoMatrix.values[3][3] = 1.0;

    return orthoMatrix;
}

Matrix4 ViewProjection::createPerspectiveProjection(double l, double r, double b, double t, double n, double f) {
    Matrix4 perspMatrix = getIdentityMatrix();

    perspMatrix.values[0][0] = (2*n) / (r-l);
    perspMatrix.values[0][2] = (r+l) / (r-l);

    perspMatrix.values[1][1] = (2*n) / (t-b);
    perspMatrix.values[1][2] = (t+b) / (t-b);

    perspMatrix.values[2][2] = -(f+n) / (f-n);
    perspMatrix.values[2][3] = (-2*f*n) / (f-n);

    perspMatrix.values[3][2] = -1.0;
    perspMatrix.values[3][3] = 0.0;

    return perspMatrix;
}


Vec3 ViewProjection::applyViewportTransformation(const Vec3& ndc, int nx, int ny) {
    Vec3 viewport;


    viewport.x = ((ndc.x + 1.0) / 2.0) * nx;
    viewport.y = ((ndc.y + 1.0) / 2.0) * ny;
    viewport.z = ( ndc.z + 1.0) / 2.0;

    return viewport;
}

Matrix4 ViewProjection::createViewportMatrix(int horRes, int verRes){
    Matrix4 viewportMatrix = getIdentityMatrix();

    viewportMatrix.values[0][0] = horRes / 2.0;
    viewportMatrix.values[0][3] = (horRes-1) / 2.0;

    viewportMatrix.values[1][1] = verRes / 2.0;
    viewportMatrix.values[1][3] = (verRes-1) / 2.0;

    viewportMatrix.values[2][2] = 0.5;
    viewportMatrix.values[2][3] = 0.5;

    return viewportMatrix;
}

