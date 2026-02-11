#ifndef DOOR_H
#define DOOR_H

#include <glm/glm.hpp>
#include <common/model.h>

class Drawable;

class Door {
public:
    float h;
    float w;
    float rotationSpeed;
    float currentRotationAngle;
    glm::vec3 x;
    glm::mat4 modelMatrix;
    bool isOpening;

    Door(glm::vec3 pos, float height, float width);

    ~Door();

    void draw(unsigned int drawable = 0);
    void update();
    
    glm::vec3 getPosition();

private:
    Drawable* door;

    
};

#endif