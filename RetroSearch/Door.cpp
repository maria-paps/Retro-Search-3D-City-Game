#include "Door.h"
#include <GL/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <common/Shader.h>
#include <common/model.h>
#include <iostream>

using namespace glm;

Door::Door(vec3 pos, float height, float width) {
    door = new Drawable("objects/cube.obj");

    h = height;
    w = width;
    x = pos;

    if (h == 0 || w == 0) {
        throw std::logic_error("Door: height or width cannot be zero");
    }

    rotationSpeed = glm::radians(0.2f);
    currentRotationAngle = glm::radians(0.0f);
    isOpening = false;
}

Door::~Door() {
    delete door;
}

void Door::draw(unsigned int drawable) {
    door->bind();
    door->draw();
}

void Door::update() {
    mat4 scale = glm::scale(mat4(), vec3(w, h, 0.1));
    mat4 translation = translate(mat4(), vec3(x.x, x.y, x.z));
    
    // opening effect
    if (isOpening) {
        if (currentRotationAngle <= glm::radians(110.0f)) {
            currentRotationAngle += rotationSpeed;

            mat4 moveRight = translate(mat4(), vec3(w / 2.0f, 0.0f, 0.0f));

            vec3 rotationAxis = vec3(0.0f, 1.0f, 0.0f);
            mat4 rotation = rotate(mat4(1.0f), currentRotationAngle, rotationAxis);

            mat4 moveBack = translate(mat4(), -vec3(w / 2.0f, 0.0f, 0.0f));

            modelMatrix = translation * moveRight * rotation * moveBack * scale;
        }
        else {
            isOpening = false; 

            currentRotationAngle = glm::radians(110.0f);

            mat4 moveRight = translate(mat4(), vec3(w / 2.0f, 0.0f, 0.0f));

            vec3 rotationAxis = vec3(0.0f, 1.0f, 0.0f);
            mat4 rotation = rotate(mat4(1.0f), currentRotationAngle, rotationAxis);

            mat4 moveBack = translate(mat4(), -vec3(w / 2.0f, 0.0f, 0.0f));

            modelMatrix = translation * moveRight * rotation * moveBack * scale;
        }
     }
     else {
            modelMatrix = translation * scale;
     }
}

glm::vec3 Door::getPosition() {
    return x;
}