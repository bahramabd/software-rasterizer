#ifndef _SCENE_H_
#define _SCENE_H_
#include "Vec3.h"
#include "Vec4.h"
#include "Color.h"
#include "Rotation.h"
#include "Scaling.h"
#include "Translation.h"
#include "Camera.h"
#include "Mesh.h"
#include "ViewProjection.h" // Include for viewing, projection, and viewport transformations
#include "Transformation.h" // Include for modeling transformations

#include <iostream>

class Scene
{
public:
	Color backgroundColor;
	bool cullingEnabled;
	std::vector<std::vector<double> > depthBuffer;
	std::vector<std::vector<Color> > image;
	std::vector<Camera *> cameras;
	std::vector<Vec3 *> vertices;
	std::vector<Color *> colorsOfVertices;
	std::vector<Scaling *> scalings;
	std::vector<Rotation *> rotations;
	std::vector<Translation *> translations;
	std::vector<Mesh *> meshes;

	Scene(const char *xmlPath);
	bool ShouldCull(const Vec3& v0, const Vec3& v1, const Vec3& v2);
    bool clip(double p, double q, double& te, double& tl);
	void rasterize(int horRes, int verRes, Vec4 v0, Vec4 v1, Vec4 v2, Color c0, Color c1, Color c2);
    bool liangBarskyClip(double& x0, double& y0, double& z0, double& r0, double& g0, double& b0,
                         double& x1, double& y1, double& z1, double& r1, double& g1, double& b1);
    void rasterizeLine(double x0, double y0, double z0, const Color& c0,
                       double x1, double y1, double z1, const Color& c1,
                       int maxWidth, int maxHeight);
	void initializeImage(Camera *camera);
	int makeBetweenZeroAnd255(double value);
	void writeImageToPPMFile(Camera *camera);
	void convertPPMToPNG(std::string ppmFileName, int osType);
	void forwardRenderingPipeline(Camera *camera);
};

#endif
