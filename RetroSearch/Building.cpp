#include "Building.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <common/Shader.h>
#include <common/model.h>
#include <iostream>

using namespace glm;

Building::Building(vec3 pos, float length, float height, float depth) {
    cube = new Drawable("objects/cube.obj");

    l = length;
    h = height; 
    d = depth;
    x = pos;

    if (l == 0 || h == 0 || d == 0) {
        throw std::logic_error("Building: length, height, or depth cannot be zero");
    }

}

Building::~Building() {
    delete cube;
}

void Building::draw(unsigned int drawable) {
    cube->bind();
    cube->draw();
}

void Building::update(){
    mat4 scale = glm::scale(mat4(), vec3(l, h, d));  
    mat4 translation = translate(mat4(), vec3(x.x, x.y, x.z));
    modelMatrix = translation * scale;
}

glm::vec3 Building::getPosition() {
    return x;
}
