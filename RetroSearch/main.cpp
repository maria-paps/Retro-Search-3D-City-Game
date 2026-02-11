// Include C++ headers
#include <iostream> 
#include <string> 

// Include GLEW
#include <GL/glew.h>

// Include GLFW 
#include <glfw3.h>

// Include GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Shader loading utilities and other
#include <common/shader.h>
#include <common/util.h>
#include <common/camera.h>
#include <common/model.h>
#include <common/texture.h>
#include <common/light.h> 

#include "Building.h"
#include "Pavement.h"
#include "Key.h"
#include "Door.h"
#include "Lock.h"

using namespace std;
using namespace glm;

// Function prototypes
void initialize();
void createContext();
void mainLoop();
void free();
void computeLightNormals(const vector<vec3>& vertices, vector<vec3>& normals);
void createBuildings(int plane_size);
void createKeys(int plane_size, vector<Building*> buildings);
void createLocks(Door* door);
void uploadLight(const Light& light);
void uploadLight2(const Light& light2);
bool checkForCameraBuildingCollision(glm::vec3& pos_b, glm::vec3& pos_c, const float& l, const float& d);
void handleCamerasBoundaries(Building& building, Camera& camera, float plane_size);
void returnToPointZero(bool zero);
bool checkForCameraExceedingPlane(glm::vec3& pos_c, const float plane_size);
void createSkyBox(float plane_size);

// Window display
#define W_WIDTH 1440   
#define W_HEIGHT 1080  
#define TITLE "RETRO SEARCH - up1083849"

// Texture width and height 
#define SHADOW_WIDTH 1440   
#define SHADOW_HEIGHT 1440  

#define planeSize 50			// length of the plane
#define planeY -1				// position of the plane on the Y-axis
#define numOfBuildings 40		// number of created buildings
#define numOfKeys  5			// try numbers between 1 and 15 for good display of locks on the door

// Global Variables
GLFWwindow* window;
Camera* camera;
Light* light;

Building* building;
Pavement* pavement;
Key* key;
Building* bigBuilding;
Door* door;
Door* openDoor;
Lock* lock;
Light* light2;
Drawable* moon;
Drawable* sphere2;
Drawable* plane;

// using building objects for sky box around the city
Building* wallBack;
Building* wallFront;
Building* wallRightSide;
Building* wallLeftSide;
Building* wallTop;

// shader program IDs
GLuint shaderProgram, depthProgram;
// texture IDs
GLuint modelDiffuseTexture, modelSpecularTexture;
// depth buffer IDs
GLuint depthFBO, depthTexture;
GLuint depthFBO2, depthTexture2;

// Textures
GLuint planeTexture, sphereTexture, buildingTexture, keyTexture,
	pavementTexture, bigBuildingTexture, doorTexture,
	lightTexture, openDoorTexture, skyBoxTexture, skyTexture;

// Vectors
std::vector<vec3> objVertices, objNormals, keyVertices, keyNormals, bbVertices, bbNormals;
std::vector<vec2> objUVs, keyUVs, bbUVs;
// vectors of pointers to objects
std::vector<Building*> buildings;		
std::vector<Pavement*> pavements;
std::vector<Key*> keys;
std::vector<Key*> collectedKeys;
std::vector<Lock*> locks;

// Locations for shaderProgram
GLuint viewMatrixLocation, projectionMatrixLocation, modelMatrixLocation;
GLuint KaLocation, KdLocation, KsLocation, NsLocation;
GLuint LaLocation, LdLocation, LsLocation;
GLuint lightPositionLocation, lightPowerLocation;
GLuint diffuseColorSampler, specularColorSampler, depthMapSampler;
GLuint useTextureLocation;
GLuint lightVPLocation;

// *************************************
GLuint LaLocation2, LdLocation2, LsLocation2;
GLuint lightPositionLocation2;
GLuint lightPowerLocation2;
GLuint diffuseColorSampler2;
GLuint specularColorSampler2;
GLuint depthMapSampler2;
GLuint lightVPLocation2;

GLuint moonPosition, sphere2Position;

// Locations for depthProgram
GLuint shadowViewProjectionLocation;
GLuint shadowModelLocation;

GLuint shadowViewProjectionLocation2;
GLuint shadowModelLocation2;


// --------------------------------------------------------------------------------------------------------------------------------------------------


// Function to return the camera to it's starting point
void returnToPointZero(bool zero) {
	if (zero) {
		camera->position = vec3(0, 2, 10);
		camera->horizontalAngle = 3.14f;
	}
	zero = false;
}

// Function to upload (make uniform) the light parameters to the shader program
void uploadLight(const Light& light) {
	glUniform4f(LaLocation, light.La.r, light.La.g, light.La.b, light.La.a);
	glUniform4f(LdLocation, light.Ld.r, light.Ld.g, light.Ld.b, light.Ld.a);
	glUniform4f(LsLocation, light.Ls.r, light.Ls.g, light.Ls.b, light.Ls.a);
	glUniform3f(lightPositionLocation, light.lightPosition_worldspace.x,
		light.lightPosition_worldspace.y, light.lightPosition_worldspace.z);
	glUniform1f(lightPowerLocation, light.power);
	
	moonPosition = lightPositionLocation;
}
// Function to upload (make uniform) the light-2 parameters to the shader program
void uploadLight2(const Light& light2) {
	glUniform4f(LaLocation2, light2.La.r, light2.La.g, light2.La.b, light2.La.a);
	glUniform4f(LdLocation2, light2.Ld.r, light2.Ld.g, light2.Ld.b, light2.Ld.a);
	glUniform4f(LsLocation2, light2.Ls.r, light2.Ls.g, light2.Ls.b, light2.Ls.a);
	glUniform3f(lightPositionLocation2, light2.lightPosition_worldspace.x,
		light2.lightPosition_worldspace.y, light2.lightPosition_worldspace.z);
	glUniform1f(lightPowerLocation2, light2.power);
	
	//sphere2Position = lightPositionLocation2;
}

// Function to compute inverse normals for lights 
void computeLightNormals(const vector<vec3>& vertices, vector<vec3>& normals) {
	normals.clear();
	normals.resize(vertices.size(), vec3(0.0f));

	for (size_t i = 0; i < vertices.size(); i += 3) {
		vec3 v0 = vertices[i];
		vec3 v1 = vertices[i + 1];
		vec3 v2 = vertices[i + 2];

		vec3 faceNormal = normalize(cross(v2 - v1, v0 - v1));

		normals[i] += faceNormal * acos(dot(normalize(v1 - v0), normalize(v2 - v0)));
		normals[i + 1] += faceNormal * acos(dot(normalize(v2 - v1), normalize(v0 - v1)));
		normals[i + 2] += faceNormal * acos(dot(normalize(v0 - v2), normalize(v1 - v2)));
	}

	for (size_t i = 0; i < normals.size(); ++i) {
		normals[i] = -normalize(normals[i]);
	}
}

// Function to create padlock objects and add them to a vector
void createLocks(Door* door) {
	locks.push_back(new Lock(vec3(door->x.x - door->w / 2.0 + 0.05, door->x.y - 0.3, door->x.z + 0.25), 0.05f));
	
	float xPos, yPos;
	
	for (int i = 0; i < keys.size() - 1; i++) {
		if (!locks.empty() && (locks.back()->getPosition().x + 0.5) <= (door->getPosition().x + door->h / 2 - 0.5)) {
			xPos = locks.back()->getPosition().x + 0.4;
			yPos = locks.back()->getPosition().y;
		}
		else if (!locks.empty() && (locks.back()->getPosition().x + 0.5) > (door->getPosition().x + door->h / 2 - 0.5)) {
			xPos = locks.front()->getPosition().x;
			yPos = locks.back()->getPosition().y - 0.5;
		}

		locks.push_back(new Lock(vec3(xPos, yPos, door->x.z + 0.25), 0.05f));
	}
}

// Function to create Building objects and add them to a vector
void createBuildings(int plane_size) {
	float t = glfwGetTime();
	srand(time(0));

	float buildingSide = 5.0;
	float pavementSide = buildingSide + 2.0;

	// attributes of Big Building ------------------------------------------------------------------------------------
	float bigBuildingSide = 10.0;
	float bigBuildingHeight = plane_size / 2;
	float doorHeight = 1.8;
	float doorWidth = plane_size / 15;
	float bbX = 0.0;									// Location variables
	float bbY = bigBuildingHeight / 2 + planeY;
	float bbZ = -8.0;

	bigBuilding = new Building(vec3(bbX, bbY, bbZ), bigBuildingSide, bigBuildingHeight, bigBuildingSide);
	door = new Door(vec3(bbX, planeSize / 30 + 0.55 + planeY, bbZ + bigBuildingSide / 2 + 0.11), doorWidth, doorHeight);
	pavement = new Pavement(vec3(bbX, planeY, bbZ), bigBuildingSide + 2.0, bigBuildingSide + 2.0);
	openDoor = new Door(vec3(bbX, planeSize / 30 + 0.55 + planeY, bbZ + bigBuildingSide / 2 + 0.01), doorWidth, doorHeight);
	// ---------------------------------------------------------------------------------------------------------------

	// Square with no buildings at the center of the plane
	float squareSize = 40.0;
	vec2 squareMin = vec2(-squareSize / 2, -squareSize / 2);
	vec2 squareMax = vec2(squareSize / 2, squareSize / 2);

	plane_size -= buildingSide / 2;					// To ensure that buildings will not be created outside of the plane
	
	for (int i = 0; i < numOfBuildings; i++) {
		// random X and Z coordinates (divisible by 5 and 7 to give the idea of blocks)
		float randomX, randomZ;
		do {
			randomX = float(round((rand() % (2 * plane_size) - plane_size) / 5) * 5);
			randomZ = float(round((rand() % (2 * plane_size) - plane_size) / 7) * 7);
		} while (randomX > squareMin.x && randomX < squareMax.x &&
			randomZ > squareMin.y && randomZ < squareMax.y);

		// Buildings will only have different (random) heights
		float buildingHeight = float(rand() % int(plane_size / 5) + 10); // range: 10 - (plane_size/5)

		vec3 position = vec3(randomX, buildingHeight / 2 + planeY, randomZ);

		bool buildingCollision = false;				// boolean variable to check if the created building would collide with an existing one 
		for (const auto& existingBuilding : buildings) {
			float distance = length(position - existingBuilding->getPosition());
			if (distance < pavementSide) {
				buildingCollision = true;
				i--;
				break;
			}
		}

		float distanceBigBuilding = length(position - bigBuilding->getPosition());
		if (distanceBigBuilding < pavementSide + 1.0) {
			buildingCollision = true;
			i--;
			break;
		}

		// new building will be created only if it doesn't collide with an existing one
		if (!buildingCollision) {
			buildings.push_back(new Building(position, buildingSide, buildingHeight, buildingSide));
			pavements.push_back(new Pavement(vec3(position.x, planeY, position.z), pavementSide, pavementSide));
		}
	}
}

// Function to create wall objects for a skybox
void createSkyBox(float plane_size) {
	wallBack = new Building(vec3(0.0, plane_size / 2 + planeY, -plane_size - 0.25), 2 * plane_size + 0.5, 2 * plane_size + 0.5, 0.5);
	wallFront = new Building(vec3(0.0, plane_size / 2 + planeY, plane_size + 0.5), 2 * plane_size + 0.5, 2 * plane_size + 0.5, 0.5);
	wallLeftSide = new Building(vec3(plane_size + 0.25, plane_size / 2 + planeY, 0.0), 0.5, 2 * plane_size + 0.5, 2 * plane_size + 0.5);
	wallRightSide = new Building(vec3(-plane_size - 0.25, plane_size / 2 + planeY, 0.0), 0.5, 2 * plane_size + 0.5, 2 * plane_size + 0.5);
	wallTop = new Building(vec3(0.0, plane_size + 2, 0.0), 2 * plane_size, 0.5, 2 * plane_size);
}

// Function to create Key objects and add them to a vector
void createKeys(int plane_size, vector<Building*> buildings) {
	float t = glfwGetTime();
	srand(time(0));

	plane_size -= 2;

	for (int i = 0; i < numOfKeys; i++) {
		// random X and Z coordinates 
		float randomX = float(rand() % (2 * plane_size) - plane_size);
		float randomZ = float(rand() % (2 * plane_size) - plane_size);

		vec3 position = vec3(randomX, planeY + 0.5, randomZ);

		bool keyBuildingCollision = false;

		for (const auto& existingBuilding : buildings) {
			float distance = length(position - existingBuilding->getPosition());
			if (distance < 6.0f) {
				keyBuildingCollision = true;
				i--;
				break;
			}
		}

		float distance = length(position - bigBuilding->getPosition());
		if (distance < bigBuilding->l + 1.5f) {
			keyBuildingCollision = true;
			i--;
		}

		// new key will be created only if it isn't inside of a building
		if (!keyBuildingCollision) {
			keys.push_back(new Key(position, 0.01f));
		}
	}
}

// Function to check if the camera collides with a building
bool checkForCameraBuildingCollision(glm::vec3& pos_b, glm::vec3& pos_c, const float& l, const float& d) {
	float halfLength = l / 2;
	float halfDepth = d / 2;

	// vector form building's center to the camera
	glm::vec3 cameraToBuilding = pos_b - pos_c;

	// distance between camera and building along each axis
	float xDistance = glm::abs(cameraToBuilding.x);
	float yDistance = glm::abs(cameraToBuilding.y);
	float zDistance = glm::abs(cameraToBuilding.z);

	// check for collision along each axis
	if (xDistance <= halfLength + 0.5 && yDistance <= halfDepth + 0.5) {
		return true;
	}
	else if (yDistance <= halfDepth + 0.5 && zDistance <= halfLength + 0.5) {
		return true;
	}
	else if (xDistance <= halfLength + 0.5 && zDistance <= halfDepth + 0.5) {
		return true;
	}

	// if there is no collision
	return false;
}

// Function to check if the camera exceedes the plane's boundaries
bool checkForCameraExceedingPlane(glm::vec3& pos_c, const float plane_size) {
	float halfSize = plane_size / 2.0f;

	// absolut distance of camera from the center of the plane
	float xDistance = glm::abs(pos_c.x);
	float yDistance = glm::abs(pos_c.y);
	float zDistance = glm::abs(pos_c.z);

	// check for camera exceeding the plane along each axis
	if (xDistance >= plane_size - 1.0) {
		return true;
	}
	if (zDistance >= plane_size - 1.0) {
		return true;
	}

	// if it doesn't exceed
	return false;
}

// Function to handle the camera's boundaries
void handleCamerasBoundaries(Building& building, Camera& camera, float plane_size) {
	// Camera and buildings
	if (checkForCameraBuildingCollision(building.x, camera.position, building.l, building.d)) {
		// absolute differences in x and z positions
		float deltaX = glm::abs(camera.position.x - building.getPosition().x);
		float deltaZ = glm::abs(camera.position.z - building.getPosition().z);

		// adjust the camera position based on the axis of collision (the axis with the greatest absolute difference)
		if (deltaX > deltaZ) {
			if (camera.position.x >= building.getPosition().x) {
				camera.position.x += 0.05;
			}
			else {
				camera.position.x -= 0.05;
			}
		}
		else {
			if (camera.position.z >= building.getPosition().z) {
				camera.position.z += 0.05;
			}
			else {
				camera.position.z -= 0.05;
			}
		}
	}

	// Camera and plane
	if (checkForCameraExceedingPlane(camera.position, plane_size)) {
		float deltaX = glm::abs(camera.position.x);
		float deltaZ = glm::abs(camera.position.z);

		if (deltaX > deltaZ) {
			if (camera.position.x >= 0.0) {
				camera.position.x -= 0.2;
			}
			else {
				camera.position.x += 0.2;
			}
		}
		else {
			if (camera.position.z >= 0.0) {
				camera.position.z -= 0.2;
			}
			else {
				camera.position.z += 0.2;
			}
		}
	}
}


// --------------------------------------------------------------------------------------------------------------------------------------------------


void createContext() {
	shaderProgram = loadShaders("ShadowMapping.vertexshader", "ShadowMapping.fragmentshader");

	depthProgram = loadShaders("Depth.vertexshader", "Depth.fragmentshader");

	// NOTE: Don't forget to delete the shader programs on the free() function !!!!

	// Pointers to uniforms
	
	// ------ shaderProgram
	projectionMatrixLocation = glGetUniformLocation(shaderProgram, "P");
	viewMatrixLocation = glGetUniformLocation(shaderProgram, "V");
	modelMatrixLocation = glGetUniformLocation(shaderProgram, "M");
	// Phong lighting
	KaLocation = glGetUniformLocation(shaderProgram, "mtl.Ka");
	KdLocation = glGetUniformLocation(shaderProgram, "mtl.Kd");
	KsLocation = glGetUniformLocation(shaderProgram, "mtl.Ks");
	NsLocation = glGetUniformLocation(shaderProgram, "mtl.Ns");
	// Moon - light source
	LaLocation = glGetUniformLocation(shaderProgram, "light.La");
	LdLocation = glGetUniformLocation(shaderProgram, "light.Ld");
	LsLocation = glGetUniformLocation(shaderProgram, "light.Ls");
	lightPositionLocation = glGetUniformLocation(shaderProgram, "light.lightPosition_worldspace");
	lightPowerLocation = glGetUniformLocation(shaderProgram, "light.power");
	diffuseColorSampler = glGetUniformLocation(shaderProgram, "diffuseColorSampler");
	specularColorSampler = glGetUniformLocation(shaderProgram, "specularColorSampler");
	// second light source
	LaLocation2 = glGetUniformLocation(shaderProgram, "light2.La");
	LdLocation2 = glGetUniformLocation(shaderProgram, "light2.Ld");
	LsLocation2 = glGetUniformLocation(shaderProgram, "light2.Ls");
	lightPositionLocation2 = glGetUniformLocation(shaderProgram, "light2.lightPosition_worldspace");
	lightPowerLocation2 = glGetUniformLocation(shaderProgram, "light2.power");
	diffuseColorSampler2 = glGetUniformLocation(shaderProgram, "diffuseColorSampler");
	specularColorSampler2 = glGetUniformLocation(shaderProgram, "specularColorSampler");
	// Texture
	useTextureLocation = glGetUniformLocation(shaderProgram, "useTexture");
	// Shadow rendering
	depthMapSampler = glGetUniformLocation(shaderProgram, "shadowMapSampler");
	lightVPLocation = glGetUniformLocation(shaderProgram, "lightVP");
	// Light-2
	depthMapSampler2 = glGetUniformLocation(shaderProgram, "shadowMapSampler");
	lightVPLocation2 = glGetUniformLocation(shaderProgram, "lightVP2");

	// ------ depthProgram
	shadowViewProjectionLocation = glGetUniformLocation(depthProgram, "VP");
	shadowModelLocation = glGetUniformLocation(depthProgram, "M");
	// Light-2
	shadowViewProjectionLocation2 = glGetUniformLocation(depthProgram, "VP");
	shadowModelLocation2 = glGetUniformLocation(depthProgram, "M");

	// Loading models

	// ------ Buildings ------

	// Loading Textures for buildings
	buildingTexture = loadBMP("textures/building_b.bmp");
	pavementTexture = loadBMP("textures/stone-floor.bmp");
	doorTexture = loadBMP("textures/blue_door.bmp");
	//doorTexture = loadBMP("textures/red_door.bmp");
	lightTexture = loadBMP("textures/light_texture.bmp");
	bigBuildingTexture = loadBMP("textures/orange_building.bmp");
	openDoorTexture = loadBMP("textures/open_door.bmp");
	skyBoxTexture = loadBMP("textures/sky2.bmp");
	skyTexture = loadBMP("textures/sky.bmp");

	createBuildings(planeSize);
	createSkyBox(planeSize);

	// ------ Keys ------
	//keyTexture = loadBMP("textures/key.bmp");
	keyTexture = loadBMP("textures/orange_texture.bmp");
	createKeys(planeSize, buildings);

	// ------ Locks ------
	createLocks(door);

	// ------ Moon -------
	loadOBJWithTiny("objects/earth.obj", objVertices, objUVs, objNormals);
	computeLightNormals(objVertices, objNormals);

	moon = new Drawable(objVertices, objUVs, objNormals);
	sphereTexture = loadBMP("textures/moon2.bmp");

	// ------ Lights ------
	//sphere2 = new Drawable(objVertices, objUVs, objNormals);

	// ------ Plane ------

	// Plane vertices
	vector<vec3> floorVertices = {
		vec3(-planeSize, planeY, -planeSize),
		vec3(-planeSize, planeY,  planeSize),
		vec3(planeSize,  planeY,  planeSize),
		vec3(planeSize,  planeY,  planeSize),
		vec3(planeSize,  planeY, -planeSize),
		vec3(-planeSize, planeY, -planeSize)
	};

	// Plane normals
	vector<vec3> floorNormals = {
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f)
	};

	// Plane uvs
	vector<vec2> floorUVs = {
		vec2(0.0f, 0.0f),
		vec2(0.0f, 1.0f),
		vec2(1.0f, 1.0f),
		vec2(1.0f, 1.0f),
		vec2(1.0f, 0.0f),
		vec2(0.0f, 0.0f),
	};

	plane = new Drawable(floorVertices, floorUVs, floorNormals);
	planeTexture = loadBMP("textures/grayPattern.bmp");

	// ---------------------------------------------------------------------------- //
	// -      Create a depth framebuffer and a texture to store the depthmap      - //
	// ---------------------------------------------------------------------------- //

	glGenFramebuffers(1, &depthFBO);
	// **Don't forget to bind the default framebuffer at the end of initialization !!!!
	glBindFramebuffer(GL_FRAMEBUFFER, depthFBO);

	glGenTextures(1, &depthTexture);
	glBindTexture(GL_TEXTURE_2D, depthTexture);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	// Color to set out of border 
	float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);


	// ---------------------------------------------------------------------------------------------
	// Light-2
	glGenFramebuffers(1, &depthFBO2);

	glBindFramebuffer(GL_FRAMEBUFFER, depthFBO2);

	glGenTextures(1, &depthTexture2);
	glBindTexture(GL_TEXTURE_2D, depthTexture2);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture2, 0);
	// ---------------------------------------------------------------------------------------------


	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		glfwTerminate();
		throw runtime_error("Frame buffer not initialized correctly");
	}

	// Binding the default framebuffer
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void free() {
	// Delete Shader Programs
	glDeleteProgram(shaderProgram);
	glDeleteProgram(depthProgram);

	// Delete buildings
	for (Building* building : buildings) {
		delete building;
	}
	buildings.clear();
	delete bigBuilding;
	delete door;
	delete openDoor;

	// Delete skybox
	delete wallBack;
	delete wallFront;
	delete wallLeftSide;
	delete wallRightSide;
	delete wallTop;

	// Delete pavements
	for (Pavement* pavement : pavements) {
		delete pavement;
	}
	pavements.clear();
	delete pavement;

	// Delete keys
	for (Key* key : keys) {
		delete key;
	}
	keys.clear();

	// Delete locks
	for (Lock* Lock : locks) {
		delete lock;
	}
	locks.clear();

	glfwTerminate();
}


void depth_pass(mat4 viewMatrix, mat4 projectionMatrix) {
	// Setting viewport to shadow map size
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);

	// Binding the depth framebuffer
	glBindFramebuffer(GL_FRAMEBUFFER, depthFBO);

	glBindFramebuffer(GL_FRAMEBUFFER, depthFBO2);

	// Cleaning the framebuffer depth information (stored from the last render)
	glClear(GL_DEPTH_BUFFER_BIT);

	// Selecting the new shader program that will output the depth component
	glUseProgram(depthProgram);

	// Sending the view and projection matrix to the shader
	mat4 view_projection = projectionMatrix * viewMatrix;
	glUniformMatrix4fv(shadowViewProjectionLocation, 1, GL_FALSE, &view_projection[0][0]);

	glUniformMatrix4fv(shadowViewProjectionLocation2, 1, GL_FALSE, &view_projection[0][0]);


	// ---- Rendering the scene ---- //

	// ------ Buildings ------
	for (int i = 0; i < buildings.size(); i++) {
		glUniformMatrix4fv(shadowModelLocation, 1, GL_FALSE, &buildings[i]->modelMatrix[0][0]);

		buildings[i]->update();
		buildings[i]->draw();
	}

	// ------ Keys ------
	for (int i = 0; i < keys.size(); i++) {
		glUniformMatrix4fv(shadowModelLocation, 1, GL_FALSE, &keys[i]->modelMatrix[0][0]);

		keys[i]->update();
		keys[i]->draw();
	}

	// ------ Big Building ------
	glUniformMatrix4fv(shadowModelLocation, 1, GL_FALSE, &bigBuilding->modelMatrix[0][0]);

	bigBuilding->update();
	bigBuilding->draw();

	// ------ Pavement ------
	glUniformMatrix4fv(shadowModelLocation, 1, GL_FALSE, &pavement->modelMatrix[0][0]);

	pavement->update();
	pavement->draw();

	// binding the default framebuffer again
	glBindFramebuffer(GL_FRAMEBUFFER, 0); // !!!!
}

void lighting_pass(mat4 viewMatrix, mat4 projectionMatrix) {
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, W_WIDTH, W_HEIGHT);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glUseProgram(shaderProgram);

	glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, &viewMatrix[0][0]);
	glUniformMatrix4fv(projectionMatrixLocation, 1, GL_FALSE, &projectionMatrix[0][0]);

	uploadLight(*light);

	// Display shadows 
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, depthTexture);
	glUniform1i(depthMapSampler, 0);

	mat4 lightVP = light->lightVP();
	glUniformMatrix4fv(lightVPLocation, 1, GL_FALSE, &lightVP[0][0]);

	uploadLight2(*light2);

	glActiveTexture(GL_TEXTURE10);
	glBindTexture(GL_TEXTURE_2D, depthTexture2);
	glUniform1i(depthMapSampler, 10);

	mat4 lightVP2 = light2->lightVP();
	glUniformMatrix4fv(lightVPLocation2, 1, GL_FALSE, &lightVP2[0][0]);


	// ----------------------------------------------------------------- //
	// --------------------- Drawing scene objects --------------------- //	
	// ----------------------------------------------------------------- //

	// NOTE: when we make a variable uniform to the shader program the value of 
	//       that variable remains the same until we upload a new value.  


	// ------ Plane ------
	mat4 planeModelMatrix = mat4();
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &planeModelMatrix[0][0]);

	// (1 == texture)
	glUniform1f(useTextureLocation, 1);
	//  --- Texture Pipeline ---
	glActiveTexture(GL_TEXTURE1);								// Activate texture position					
	glBindTexture(GL_TEXTURE_2D, planeTexture);					// Assign texture to position 
	glUniform1i(diffuseColorSampler, 1);						// Assign sampler to that position

	plane->bind();
	plane->draw();

	// ------ Moon ------
	mat4 moonModelMatrix = translate(mat4(), vec3(light->lightPosition_worldspace)) * scale(mat4(), vec3(0.5));
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &moonModelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, sphereTexture);
	glUniform1i(diffuseColorSampler, 2);

	moon->bind();
	moon->draw();

	// ------ Buildings ------
	for (int i = 0; i < buildings.size(); i++) {
		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &buildings[i]->modelMatrix[0][0]);

		glUniform1i(useTextureLocation, 1);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, buildingTexture);
		glUniform1i(diffuseColorSampler, 3);

		buildings[i]->update();
		buildings[i]->draw();

		// ------ Pavements ------
		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &pavements[i]->modelMatrix[0][0]);

		glUniform1i(useTextureLocation, 1);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, pavementTexture);
		glUniform1i(diffuseColorSampler, 4);

		pavements[i]->update();
		pavements[i]->draw();
	}

	// ------ Keys ------
	for (int i = 0; i < keys.size(); i++) {
		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &keys[i]->modelMatrix[0][0]);

		glUniform1i(useTextureLocation, 1);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, keyTexture);
		glUniform1i(diffuseColorSampler, 5);

		keys[i]->update();
		keys[i]->draw();
	}

	// ------ Locks ------
	for (int i = 0; i < locks.size(); i++) {
		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &locks[i]->modelMatrix[0][0]);

		glUniform1i(useTextureLocation, 1);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, keyTexture);
		glUniform1i(diffuseColorSampler, 5);

		locks[i]->update();
		locks[i]->draw();
	}

	// ------ Big Building ------
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &bigBuilding->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE6);
	glBindTexture(GL_TEXTURE_2D, bigBuildingTexture);
	glUniform1i(diffuseColorSampler, 6);

	bigBuilding->update();
	bigBuilding->draw();

	// ------ Sky Box ------
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &wallBack->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE12);
	glBindTexture(GL_TEXTURE_2D, skyBoxTexture);
	glUniform1i(diffuseColorSampler, 12);

	wallBack->update();
	wallBack->draw();
	//
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &wallFront->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE13);
	glBindTexture(GL_TEXTURE_2D, skyBoxTexture);
	glUniform1i(diffuseColorSampler, 13);

	wallFront->update();
	wallFront->draw();
	//
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &wallLeftSide->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE14);
	glBindTexture(GL_TEXTURE_2D, skyBoxTexture);
	glUniform1i(diffuseColorSampler, 14);

	wallLeftSide->update();
	wallLeftSide->draw();
	//
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &wallRightSide->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE15);
	glBindTexture(GL_TEXTURE_2D, skyBoxTexture);
	glUniform1i(diffuseColorSampler, 15);

	wallRightSide->update();
	wallRightSide->draw();
	//
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &wallTop->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE16);
	glBindTexture(GL_TEXTURE_2D, skyTexture);
	glUniform1i(diffuseColorSampler, 16);

	wallTop->update();
	wallTop->draw();

	// ------ Door ------
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &door->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE7);
	glBindTexture(GL_TEXTURE_2D, doorTexture);
	glUniform1i(diffuseColorSampler, 7);

	door->update();
	door->draw();

	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &openDoor->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE11);
	glBindTexture(GL_TEXTURE_2D, openDoorTexture);
	glUniform1i(diffuseColorSampler, 11);

	openDoor->update();
	openDoor->draw();

	// ------ Pavement ------
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &pavement->modelMatrix[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE8);
	glBindTexture(GL_TEXTURE_2D, pavementTexture);
	glUniform1i(diffuseColorSampler, 8);

	pavement->update();
	pavement->draw();

	// ------ Big Building Light ------
	/*
	mat4 sphereModelMatrix2 = translate(mat4(), vec3(light2->lightPosition_worldspace)) * scale(mat4(), vec3(0.25));
	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &sphereModelMatrix2[0][0]);

	glUniform1i(useTextureLocation, 1);

	glActiveTexture(GL_TEXTURE9);
	glBindTexture(GL_TEXTURE_2D, lightTexture);
	glUniform1i(diffuseColorSampler, 9);

	sphere2->bind();
	sphere2->draw();
	*/
}

void mainLoop() {
	float t = glfwGetTime();

	do {
		float currentTime = glfwGetTime();
		float dt = currentTime - t;

		// Light that moves with the camera
		light2 = new Light(window,
			vec4{ 1, 1, 1, 1 },
			vec4{ 0.4, 0.4, 0.4, 0.4 },
			vec4{ 1, 1, 1, 1 },
			vec3(camera->position.x, camera->position.y + 2, camera->position.z),
			5.0f
		);

		// Moon
		light->update();
		mat4 light_proj = light->projectionMatrix;
		mat4 light_view = light->viewMatrix;

		// Light-2
		light2->update();
		mat4 light_proj2 = light2->projectionMatrix;
		mat4 light_view2 = light2->viewMatrix;

		// Create the depth buffer
		depth_pass(light_view, light_proj);
		depth_pass(light_view2, light_proj2);	// Light-2

		// Getting camera information
		camera->update();
		mat4 projectionMatrix = camera->projectionMatrix;
		mat4 viewMatrix = camera->viewMatrix;

		// Collision handling between camera and buildings
		for (int i = 0; i < buildings.size(); i++) {
			handleCamerasBoundaries(*buildings[i], *camera, planeSize);
		}

		handleCamerasBoundaries(*bigBuilding, *camera, planeSize);

		if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
			returnToPointZero(true);
		}

		// Collect keys
		for (int i = 0; i < keys.size(); i++) {
			if (length(camera->position - keys[i]->getPosition()) < 2) {
				collectedKeys.push_back(keys[i]);
				keys.erase(keys.begin() + i);
			}
		}

		// Remove locks
		for (int i = 0; i < collectedKeys.size(); i++) {
			if ((length(camera->position.x - door->getPosition().x) < door->w && length(camera->position.z - door->getPosition().z) < door->w) && !locks.empty()) {
				locks.pop_back();
				collectedKeys.pop_back();
			}
		}

		// Open door - PLAYER WINS
		if (locks.empty()) {
			door->isOpening = true;
			camera->position = vec3(0.0f, 2.0f, 5.0f);
		}

		lighting_pass(viewMatrix, projectionMatrix);

		glfwSwapBuffers(window);
		glfwPollEvents();

	} while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
		glfwWindowShouldClose(window) == 0);
}


void initialize() {
	// Initialize GLFW
	if (!glfwInit()) {
		throw runtime_error("Failed to initialize GLFW\n");
	}

	glfwWindowHint(GLFW_SAMPLES, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // To make MacOS happy
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Open a window and create its OpenGL context
	window = glfwCreateWindow(W_WIDTH, W_HEIGHT, TITLE, NULL, NULL);
	if (window == NULL) {
		glfwTerminate();
		throw runtime_error(string(string("Failed to open GLFW window.") +
			" If you have an Intel GPU, they are not 3.3 compatible." +
			"Try the 2.1 version.\n"));
	}
	glfwMakeContextCurrent(window);

	// Start GLEW extension handler
	glewExperimental = GL_TRUE;

	// Initialize GLEW
	if (glewInit() != GLEW_OK) {
		glfwTerminate();
		throw runtime_error("Failed to initialize GLEW\n");
	}

	// Ensure we can capture the escape key being pressed below
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

	// Hide the mouse and enable unlimited movement
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Set the mouse at the center of the screen
	glfwPollEvents();
	glfwSetCursorPos(window, W_WIDTH / 2, W_HEIGHT / 2);

	// Background color
	glClearColor(0.047, 0.173, 0.141, 1.0);

	// Enable depth test
	glEnable(GL_DEPTH_TEST);

	// Accept fragment if it closer to the camera than the former one
	glDepthFunc(GL_LESS);

	// Cull triangles which normal is not towards the camera
	glEnable(GL_CULL_FACE);

	// Enable texturing and bind the depth texture
	glEnable(GL_TEXTURE_2D);

	// Log
	logGLParameters();

	// Create camera
	camera = new Camera(window);

	// Moon - Light source
	light = new Light(window,
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec4{ 1, 1, 1, 1 },
		vec3{ 0, planeSize, 15 },							// Position
		50.0f												// Power
	);

	// Light-2
	/*
	light2 = new Light(window,
		vec4{ 1, 1, 1, 1 },
		vec4{ 0.1, 0.1, 0.1, 0.1 },
		vec4{ 1, 1, 1, 1 },
		vec3{ 0, planeSize/15 + planeY + 0.65, -3 },
		5.0f
	);
	*/
}

int main(void) {
	try {
		initialize();
		createContext();
		mainLoop();
		free();
	}
	catch (exception& ex) {
		cout << ex.what() << endl;
		getchar();
		free();
		return -1;
	}

	return 0;
}
