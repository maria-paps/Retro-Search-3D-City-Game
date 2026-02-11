#include "Key.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <common/Shader.h>
#include <common/model.h>
#include <iostream>

using namespace glm;

Key::Key(vec3 pos, float size) {
    key = new Drawable("objects/key.obj");

    x = pos;
    s = size;
    rotationSpeed = glm::radians(0.2f);
    currentRotationAngle = 0.0f;

    if (s == 0) {
        throw std::logic_error("Key: size cannot be zero");
    }
}

Key::~Key() {
    delete key;
}

void Key::draw(unsigned int drawable) {
    key->bind();
    key->draw();
}

void Key::update() {
    mat4 scale = glm::scale(mat4(), vec3(s, s, s));
    mat4 translation = translate(mat4(), vec3(x.x, x.y, x.z));

    currentRotationAngle += rotationSpeed;
    mat4 rotation = rotate(mat4(1.0f), currentRotationAngle, vec3(0.0f, 1.0f, 0.0f));
    modelMatrix = translation * scale * rotation;
}

glm::vec3 Key::getPosition() {
    return x;
}
