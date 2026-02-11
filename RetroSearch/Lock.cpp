#include "Lock.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <common/Shader.h>
#include <common/model.h>
#include <iostream>

using namespace glm;

Lock::Lock(vec3 pos, float size) {
    lock = new Drawable("objects/lock.obj");

    x = pos;
    s = size;

    if (s == 0) {
        throw std::logic_error("Lock: size cannot be zero");
    }
}

Lock::~Lock() {
    delete lock;
}

void Lock::draw(unsigned int drawable) {
    lock->bind();
    lock->draw();
}

void Lock::update() {
    mat4 scale = glm::scale(mat4(), vec3(s, s, s));
    mat4 translation = translate(mat4(), vec3(x.x, x.y, x.z));
    mat4 rotation = rotate(mat4(1.0f), glm::radians(90.f), vec3(-1.0f, 0.0f, 0.0f));
    modelMatrix = translation * scale * rotation;
}

glm::vec3 Lock::getPosition() {
    return x;
}
