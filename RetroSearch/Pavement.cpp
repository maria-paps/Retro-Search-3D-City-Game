#include "Pavement.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <common/Shader.h>
#include <common/model.h>
#include <iostream>

using namespace glm;

Pavement::Pavement(vec3 pos, float length, float depth) {
    pavement = new Drawable("objects/cube.obj");

    l = length;
    d = depth;
    x = pos;

    if (l == 0 ||  d == 0) {
        throw std::logic_error("Pavement: length or depth cannot be zero");
    }
}

Pavement::~Pavement() {
    delete pavement;
}

void Pavement::draw(unsigned int drawable) {
    pavement->bind();
    pavement->draw();
}

void Pavement::update() {
    mat4 scale = glm::scale(mat4(), vec3(l, 0.1, d)); 
    mat4 translation = translate(mat4(), vec3(x.x, x.y, x.z));
    modelMatrix = translation * scale;
}

glm::vec3 Pavement::getPosition() {
    return x;
}
