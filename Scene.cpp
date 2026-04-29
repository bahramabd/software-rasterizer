#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <cstring>
#include <string>
#include <vector>
#include <cmath>

#include "tinyxml2.h"
#include "Triangle.h"
#include "Helpers.h"
#include "Scene.h"

using namespace tinyxml2;
using namespace std;

/*
	Parses XML file
*/
Scene::Scene(const char *xmlPath)
{
	const char *str;
	XMLDocument xmlDoc;
	XMLElement *xmlElement;

	xmlDoc.LoadFile(xmlPath);

	XMLNode *rootNode = xmlDoc.FirstChild();

	// read background color
	xmlElement = rootNode->FirstChildElement("BackgroundColor");
	str = xmlElement->GetText();
	sscanf(str, "%lf %lf %lf", &backgroundColor.r, &backgroundColor.g, &backgroundColor.b);

	// read culling
	xmlElement = rootNode->FirstChildElement("Culling");
	if (xmlElement != NULL)
	{
		str = xmlElement->GetText();

		if (strcmp(str, "enabled") == 0)
		{
			this->cullingEnabled = true;
		}
		else
		{
			this->cullingEnabled = false;
		}
	}

	// read cameras
	xmlElement = rootNode->FirstChildElement("Cameras");
	XMLElement *camElement = xmlElement->FirstChildElement("Camera");
	XMLElement *camFieldElement;
	while (camElement != NULL)
	{
		Camera *camera = new Camera();

		camElement->QueryIntAttribute("id", &camera->cameraId);

		// read projection type
		str = camElement->Attribute("type");

		if (strcmp(str, "orthographic") == 0)
		{
			camera->projectionType = ORTOGRAPHIC_PROJECTION;
		}
		else
		{
			camera->projectionType = PERSPECTIVE_PROJECTION;
		}

		camFieldElement = camElement->FirstChildElement("Position");
		str = camFieldElement->GetText();
		sscanf(str, "%lf %lf %lf", &camera->position.x, &camera->position.y, &camera->position.z);

		camFieldElement = camElement->FirstChildElement("Gaze");
		str = camFieldElement->GetText();
		sscanf(str, "%lf %lf %lf", &camera->gaze.x, &camera->gaze.y, &camera->gaze.z);

		camFieldElement = camElement->FirstChildElement("Up");
		str = camFieldElement->GetText();
		sscanf(str, "%lf %lf %lf", &camera->v.x, &camera->v.y, &camera->v.z);

		camera->gaze = normalizeVec3(camera->gaze);
		camera->u = crossProductVec3(camera->gaze, camera->v);
		camera->u = normalizeVec3(camera->u);

		camera->w = inverseVec3(camera->gaze);
		camera->v = crossProductVec3(camera->u, camera->gaze);
		camera->v = normalizeVec3(camera->v);

		camFieldElement = camElement->FirstChildElement("ImagePlane");
		str = camFieldElement->GetText();
		sscanf(str, "%lf %lf %lf %lf %lf %lf %d %d",
			   &camera->left, &camera->right, &camera->bottom, &camera->top,
			   &camera->near, &camera->far, &camera->horRes, &camera->verRes);

		camFieldElement = camElement->FirstChildElement("OutputName");
		str = camFieldElement->GetText();
		camera->outputFilename = string(str);

		this->cameras.push_back(camera);

		camElement = camElement->NextSiblingElement("Camera");
	}

	// read vertices
	xmlElement = rootNode->FirstChildElement("Vertices");
	XMLElement *vertexElement = xmlElement->FirstChildElement("Vertex");
	int vertexId = 1;

	while (vertexElement != NULL)
	{
		Vec3 *vertex = new Vec3();
		Color *color = new Color();

		vertex->colorId = vertexId;

		str = vertexElement->Attribute("position");
		sscanf(str, "%lf %lf %lf", &vertex->x, &vertex->y, &vertex->z);

		str = vertexElement->Attribute("color");
		sscanf(str, "%lf %lf %lf", &color->r, &color->g, &color->b);

		this->vertices.push_back(vertex);
		this->colorsOfVertices.push_back(color);

		vertexElement = vertexElement->NextSiblingElement("Vertex");

		vertexId++;
	}

	// read translations
	xmlElement = rootNode->FirstChildElement("Translations");
	XMLElement *translationElement = xmlElement->FirstChildElement("Translation");
	while (translationElement != NULL)
	{
		Translation *translation = new Translation();

		translationElement->QueryIntAttribute("id", &translation->translationId);

		str = translationElement->Attribute("value");
		sscanf(str, "%lf %lf %lf", &translation->tx, &translation->ty, &translation->tz);

		this->translations.push_back(translation);

		translationElement = translationElement->NextSiblingElement("Translation");
	}

	// read scalings
	xmlElement = rootNode->FirstChildElement("Scalings");
	XMLElement *scalingElement = xmlElement->FirstChildElement("Scaling");
	while (scalingElement != NULL)
	{
		Scaling *scaling = new Scaling();

		scalingElement->QueryIntAttribute("id", &scaling->scalingId);
		str = scalingElement->Attribute("value");
		sscanf(str, "%lf %lf %lf", &scaling->sx, &scaling->sy, &scaling->sz);

		this->scalings.push_back(scaling);

		scalingElement = scalingElement->NextSiblingElement("Scaling");
	}

	// read rotations
	xmlElement = rootNode->FirstChildElement("Rotations");
	XMLElement *rotationElement = xmlElement->FirstChildElement("Rotation");
	while (rotationElement != NULL)
	{
		Rotation *rotation = new Rotation();

		rotationElement->QueryIntAttribute("id", &rotation->rotationId);
		str = rotationElement->Attribute("value");
		sscanf(str, "%lf %lf %lf %lf", &rotation->angle, &rotation->ux, &rotation->uy, &rotation->uz);

		this->rotations.push_back(rotation);

		rotationElement = rotationElement->NextSiblingElement("Rotation");
	}

	// read meshes
	xmlElement = rootNode->FirstChildElement("Meshes");

	XMLElement *meshElement = xmlElement->FirstChildElement("Mesh");
	while (meshElement != NULL)
	{
		Mesh *mesh = new Mesh();

		meshElement->QueryIntAttribute("id", &mesh->meshId);

		// read projection type
		str = meshElement->Attribute("type");

		if (strcmp(str, "wireframe") == 0)
		{
			mesh->type = WIREFRAME_MESH;
		}
		else
		{
			mesh->type = SOLID_MESH;
		}

		// read mesh transformations
		XMLElement *meshTransformationsElement = meshElement->FirstChildElement("Transformations");
		XMLElement *meshTransformationElement = meshTransformationsElement->FirstChildElement("Transformation");

		while (meshTransformationElement != NULL)
		{
			char transformationType;
			int transformationId;

			str = meshTransformationElement->GetText();
			sscanf(str, "%c %d", &transformationType, &transformationId);

			mesh->transformationTypes.push_back(transformationType);
			mesh->transformationIds.push_back(transformationId);

			meshTransformationElement = meshTransformationElement->NextSiblingElement("Transformation");
		}

		mesh->numberOfTransformations = mesh->transformationIds.size();

		// read mesh faces
		char *row;
		char *cloneStr;
		int v1, v2, v3;
		XMLElement *meshFacesElement = meshElement->FirstChildElement("Faces");
		str = meshFacesElement->GetText();
		cloneStr = strdup(str);

		row = strtok(cloneStr, "\n");
		while (row != NULL)
		{
			int result = sscanf(row, "%d %d %d", &v1, &v2, &v3);

			if (result != EOF)
			{
				mesh->triangles.push_back(Triangle(v1, v2, v3));
			}
			row = strtok(NULL, "\n");
		}
		mesh->numberOfTriangles = mesh->triangles.size();
		this->meshes.push_back(mesh);

		meshElement = meshElement->NextSiblingElement("Mesh");
	}
}

/*
	Initializes image with background color
*/
void Scene::initializeImage(Camera *camera)
{
	if (this->image.empty())
	{
		for (int i = 0; i < camera->horRes; i++)
		{	
			vector<double> rowOfDepths;
			vector<Color> rowOfColors;

			for (int j = 0; j < camera->verRes; j++)
			{
				rowOfColors.push_back(this->backgroundColor);
				rowOfDepths.push_back(1.0001);
			}
			this->depthBuffer.push_back(rowOfDepths);
			this->image.push_back(rowOfColors);

		}
	}
	else
	{
		for (int i = 0; i < camera->horRes; i++)
		{
			for (int j = 0; j < camera->verRes; j++)
			{
				this->image[i][j].r = this->backgroundColor.r;
				this->image[i][j].g = this->backgroundColor.g;
				this->image[i][j].b = this->backgroundColor.b;
				this->depthBuffer[i][j] = 1.0001;
			}
		}
	}
}

/*
	If given value is less than 0, converts value to 0.
	If given value is more than 255, converts value to 255.
	Otherwise returns value itself.
*/
int Scene::makeBetweenZeroAnd255(double value)
{
	if (value >= 255.0)
		return 255;
	if (value <= 0.0)
		return 0;
	return (int)(value);
}


/*
	Writes contents of image (Color**) into a PPM file.
*/
void Scene::writeImageToPPMFile(Camera *camera)
{
	ofstream fout;

	fout.open(camera->outputFilename.c_str());

	fout << "P3" << endl;
	fout << "# " << camera->outputFilename << endl;
	fout << camera->horRes << " " << camera->verRes << endl;
	fout << "255" << endl;

	for (int j = camera->verRes - 1; j >= 0; j--)
	{
		for (int i = 0; i < camera->horRes; i++)
		{
			fout << makeBetweenZeroAnd255(this->image[i][j].r) << " "
				 << makeBetweenZeroAnd255(this->image[i][j].g) << " "
				 << makeBetweenZeroAnd255(this->image[i][j].b) << " ";
		}
		fout << endl;
	}
	fout.close();
}

/*
	Converts PPM image in given path to PNG file, by calling ImageMagick's 'convert' command.
	os_type == 1 		-> Ubuntu
	os_type == 2 		-> Windows
	os_type == other	-> No conversion
*/
void Scene::convertPPMToPNG(string ppmFileName, int osType)
{
	string command;

	// call command on Ubuntu
	if (osType == 1)
	{
		command = "./magick " + ppmFileName + " " + ppmFileName + ".png";
		system(command.c_str());
	}

	// call command on Windows
	else if (osType == 2)
	{
		command = "magick " + ppmFileName + " " + ppmFileName + ".png";
		system(command.c_str());
	}

	// default action - don't do conversion
	else
	{
	}
}

bool Scene::ShouldCull(const Vec3& v0, const Vec3& v1, const Vec3& v2) {
    Vec3 edge01 = subtractVec3(v1, v0);
    Vec3 edge02 = subtractVec3(v2, v0);
    Vec3 normal = normalizeVec3(crossProductVec3(edge01, edge02));
    double dotProduct = dotProductVec3(normal, v0);
    return (dotProduct < 0);
}

bool Scene::clip(double denominator, double numerator, double& te, double& tl) {
    if (denominator > 0) {
        double tEntry = numerator / denominator;
        if (tEntry > tl) {
            return false;
        }
        te = std::max(te, tEntry);
    } else if (denominator < 0) {
        double tExit = numerator / denominator;
        if (tExit < te) {
            return false;
        }
        tl = std::min(tl, tExit);
    } else {
        if (numerator > 0) {
            return false;
        }
    }
    return te <= tl;
}




bool Scene::liangBarskyClip(double& x0, double& y0, double& z0, double& r0, double& g0, double& b0,
    double& x1, double& y1, double& z1, double& r1, double& g1, double& b1) {

    double te = 0.0, tl = 1.0;
    if (!clip(x1 - x0, -1 - x0, te, tl)) return false;
    if (!clip(-(x1 - x0), x0 - 1, te, tl)) return false;
    if (!clip(y1 - y0, -1 - y0, te, tl)) return false;
    if (!clip(-(y1 - y0), y0 - 1, te, tl)) return false;
    if (!clip(z1 - z0, -1 - z0, te, tl)) return false;
    if (!clip(-(z1 - z0), z0 - 1, te, tl)) return false;
    if (te > 0) {
        x0 += te * (x1 - x0);
        y0 += te * (y1 - y0);
        z0 += te * (z1 - z0);
        r0 += te * (r1 - r0);
        g0 += te * (g1 - g0);
        b0 += te * (b1 - b0);
    }
    if (tl < 1) {
        x1 = x0 + tl * (x1 - x0);
        y1 = y0 + tl * (y1 - y0);
        z1 = z0 + tl * (z1 - z0);
        r1 = r0 + tl * (r1 - r0);
        g1 = g0 + tl * (g1 - g0);
        b1 = b0 + tl * (b1 - b0);
    }

    return true;
}
void Scene::rasterize(
    int horRes, int verRes, Vec4 v0, Vec4 v1, Vec4 v2, Color c0, Color c1, Color c2) {

    auto edge = [](double x0, double y0, double x1, double y1, double px, double py) { return ((px-x0)*(y1-y0)) - ((py-y0)*(x1-x0)); };
    auto colorMult = [](const Color c, double x) { return Color(c.r*x, c.g*x, c.b*x); };

    int min_x = std::max(0, static_cast<int>(std::floor(std::min(v0.x, min(v1.x, v2.x)))));
    int max_x = std::min(horRes - 1, static_cast<int>(std::ceil(std::max(v0.x, max(v1.x, v2.x)))));
    int min_y = std::max(0, static_cast<int>(std::floor(std::min(v0.y, min(v1.y, v2.y)))));
    int max_y = std::min(verRes - 1, static_cast<int>(std::ceil(std::max(v0.y, max(v1.y, v2.y)))));

    double a = edge(v0.x, v0.y, v1.x, v1.y, v2.x, v2.y);//sahe

    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            double alpha = edge(v1.x, v1.y, v2.x, v2.y, x+0.5, y+0.5) /a;
            double beta = edge(v2.x, v2.y, v0.x, v0.y, x+0.5, y+0.5) /a;
            double gamma = edge(v0.x, v0.y, v1.x, v1.y, x+0.5, y+0.5) /a;

            if (alpha >= 0 && beta >= 0 && gamma >= 0) {
                double val = alpha * v0.z + beta * v1.z + gamma * v2.z;
                if (depthBuffer[x][y] > val) {


                    depthBuffer[x][y] = val;

                    Color pixel = colorMult(c0, alpha);
                    pixel.r += colorMult(c1, beta).r + colorMult(c2, gamma).r;
                    pixel.g += colorMult(c1, beta).g + colorMult(c2, gamma).g;
                    pixel.b += colorMult(c1, beta).b + colorMult(c2, gamma).b;

                    image[x][y] = pixel;
                }
            }
        }
    }
}//qurtarib



void Scene::rasterizeLine(double startX, double startY, double startZ, const Color& startColor,
                          double endX, double endY, double endZ, const Color& endColor,
                          int imageWidth, int imageHeight) {
    double slopeValue = std::abs((endY - startY) / (endX - startX));
    int stepY = 1;

    if (slopeValue >= 0 && slopeValue <= 1) {
        if (startX > endX) {
            std::swap(startX, endX);
            std::swap(startY, endY);
            std::swap(startZ, endZ);
            std::swap(const_cast<Color&>(startColor), const_cast<Color&>(endColor));
        }
        if (startY > endY) {
            stepY = -1;
        }

        Color currentColor = startColor;
        int pixelY = static_cast<int>(startY);
        int decisionVariable = static_cast<int>((startY - endY) + stepY * (endX - startX) * 0.5);
	
        double colorChangeR = (endColor.r - startColor.r) / (endX - startX);
        double colorChangeG = (endColor.g - startColor.g) / (endX - startX);
        double colorChangeB = (endColor.b - startColor.b) / (endX - startX);

        for (int pixelX = static_cast<int>(startX); pixelX <= static_cast<int>(endX); ++pixelX) {
            if (!(pixelX >= 0 && pixelX < imageWidth && pixelY >= 0 && pixelY < imageHeight)) {
                continue;
            }
            if (depthBuffer[pixelX][pixelY] > startZ) {
                depthBuffer[pixelX][pixelY] = startZ;
                image[pixelX][pixelY] = currentColor;
            }
            currentColor.r += colorChangeR;
            currentColor.g += colorChangeG;
            currentColor.b += colorChangeB;
            if (stepY * decisionVariable < 0) {
                pixelY += stepY;
                decisionVariable += static_cast<int>((startY - endY) + (endX - startX) * stepY);
            } else {
                decisionVariable += static_cast<int>(startY - endY);
            }
        }
    } else if (slopeValue > 1) {
        if (startY > endY) {
            std::swap(startX, endX);
            std::swap(startY, endY);
            std::swap(startZ, endZ);
            std::swap(const_cast<Color&>(startColor), const_cast<Color&>(endColor));
        }
        if (startX > endX) {
            stepY = -1;
        }

        Color currentColor = startColor;
        int pixelX = static_cast<int>(startX);
        int decisionVariable = static_cast<int>((endX - startX) + stepY * (startY - endY) * 0.5);

        double colorChangeR = (endColor.r - startColor.r) / (endY - startY);
        double colorChangeG = (endColor.g - startColor.g) / (endY - startY);
        double colorChangeB = (endColor.b - startColor.b) / (endY - startY);

        for (int pixelY = static_cast<int>(startY); pixelY <= static_cast<int>(endY); ++pixelY) {
            if (!(pixelX >= 0 && pixelX < imageWidth && pixelY >= 0 && pixelY < imageHeight)) {
                continue;
            }
            if (depthBuffer[pixelX][pixelY] > startZ) {
                depthBuffer[pixelX][pixelY] = startZ;
                image[pixelX][pixelY] = currentColor;
            }
            currentColor.r += colorChangeR;
            currentColor.g += colorChangeG;
            currentColor.b += colorChangeB;
            if (-stepY * decisionVariable < 0) {
                pixelX += stepY;
                decisionVariable += static_cast<int>((endX - startX) + stepY * (startY - endY));
            } else {
                decisionVariable += static_cast<int>(endX - startX);
            }
        }
    }
}


Matrix4 initializeProjection(Camera* camera){
	if (camera->projectionType == PERSPECTIVE_PROJECTION){
		return ViewProjection::createPerspectiveProjection(camera->left, camera->right, camera->bottom, camera->top, camera->near, camera->far);
	}
	else if (camera->projectionType == ORTOGRAPHIC_PROJECTION){
		return ViewProjection::createOrthographicProjection(camera->left, camera->right, camera->bottom, camera->top, camera->near, camera->far);
	}
	else {
		return getIdentityMatrix();
	}
}



void Scene::forwardRenderingPipeline(Camera* camera) {
    Matrix4 matrix_camera = ViewProjection::createViewMatrix(*camera);
    Matrix4 matrix_view = ViewProjection::createViewportMatrix(camera->horRes, camera->verRes);
    Matrix4 matrix_proj = initializeProjection(camera);
	
    for (Mesh* mesh : this->meshes) {

        Matrix4 matrix_last = multiplyMatrixWithMatrix(multiplyMatrixWithMatrix(matrix_proj, matrix_camera),
																		Transformation::applyTransformations(*mesh, this->translations, this->scalings, this->rotations));

        for (Triangle& triangle : mesh->triangles) {


            const Vec3* v0 = this->vertices[triangle.vertexIds[0] - 1];
            const Vec3* v1 = this->vertices[triangle.vertexIds[1] - 1];
            const Vec3* v2 = this->vertices[triangle.vertexIds[2] - 1];

            const Color* c0 = this->colorsOfVertices[v0->colorId - 1];
            const Color* c1 = this->colorsOfVertices[v1->colorId - 1];
            const Color* c2 = this->colorsOfVertices[v2->colorId - 1];

            std::vector<Vec4> vertex11;
            vertex11.push_back(multiplyMatrixWithVec4(matrix_last, Vec4(v0->x, v0->y, v0->z, 1.0)));
            vertex11.push_back(multiplyMatrixWithVec4(matrix_last, Vec4(v1->x, v1->y, v1->z, 1.0)));
            vertex11.push_back(multiplyMatrixWithVec4(matrix_last, Vec4(v2->x, v2->y, v2->z, 1.0)));
			if (this->cullingEnabled) {
                Vec3 v110 = {vertex11[0].x, vertex11[0].y, vertex11[0].z, v0->colorId};
                Vec3 v111 = {vertex11[1].x, vertex11[1].y, vertex11[1].z, v1->colorId};
                Vec3 v112 = {vertex11[2].x, vertex11[2].y, vertex11[2].z, v2->colorId};

                if (ShouldCull(v110, v111, v112)) {
                    continue;
                }
            }
			

			if (mesh->type == WIREFRAME_MESH) {
				
                std::vector<Vec4> postPerspectiveVertices;
                for (const auto& vertex : vertex11) {
                    postPerspectiveVertices.push_back(Vec4{
                        vertex.x / vertex.t,
                        vertex.y / vertex.t,
                        vertex.z / vertex.t,
                        1
                    });
                }

                std::vector<std::pair<Vec4, Vec4>> edges = {
                    {postPerspectiveVertices[0], postPerspectiveVertices[1]},
                    {postPerspectiveVertices[1], postPerspectiveVertices[2]},
                    {postPerspectiveVertices[2], postPerspectiveVertices[0]}
                };

                int visibleLineCount = 0;
                for (size_t i = 0; i < edges.size(); ++i) {
                    const auto& edge = edges[i];

                    double x0 = edge.first.x, y0 = edge.first.y, z0 = edge.first.z;
                    double x1 = edge.second.x, y1 = edge.second.y, z1 = edge.second.z;

                    double r0, g0, b0, r1, g1, b1;
                    if (i == 0) {
                        r0 = c0->r; g0 = c0->g; b0 = c0->b;
                        r1 = c1->r; g1 = c1->g; b1 = c1->b;
                    } else if (i == 1) {
                        r0 = c1->r; g0 = c1->g; b0 = c1->b;
                        r1 = c2->r; g1 = c2->g; b1 = c2->b;
                    } else if (i == 2) {
                        r0 = c2->r; g0 = c2->g; b0 = c2->b;
                        r1 = c0->r; g1 = c0->g; b1 = c0->b;
                    }



                    if (liangBarskyClip(x0, y0, z0, r0, g0, b0, x1, y1, z1, r1, g1, b1)) {
                        visibleLineCount++;
                        Vec4 v0PostViewport = multiplyMatrixWithVec4(matrix_view, Vec4{x0, y0, z0, 1});
                        Vec4 v1PostViewport = multiplyMatrixWithVec4(matrix_view, Vec4{x1, y1, z1, 1});
						 rasterizeLine(
							v0PostViewport.x, v0PostViewport.y, v0PostViewport.z, Color{r0, g0, b0},
							v1PostViewport.x, v1PostViewport.y, v1PostViewport.z, Color{r1, g1, b1},
							camera->horRes, camera->verRes);
                       
                    }
                }	
			}


   

			else if (mesh->type == SOLID_MESH){
                std::vector<Vec4> vertex3;

                for (const auto& vertex : vertex11) {
                    vertex3.push_back(multiplyMatrixWithVec4(matrix_view, Vec4({ vertex.x/vertex.t, vertex.y/vertex.t, vertex.z/vertex.t, 1 })));
                }
                rasterize(camera->horRes, camera->verRes, vertex3[0], vertex3[1], vertex3[2], *c0, *c1, *c2);
            }
        }
    }
}



