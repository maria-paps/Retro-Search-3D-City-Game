#ifndef KEY_H
#define KEY_H

#include <glm/glm.hpp>
#include <common/model.h>

class Drawable;

class Key {
public:
    float s;
    glm::vec3 x;
    glm::mat4 modelMatrix;
    float rotationSpeed;
    float currentRotationAngle;

    Key(glm::vec3 pos, float size);

    ~Key();

    void draw(unsigned int drawable = 0);
    void update();

    glm::vec3 getPosition();

private:
    Drawable* key;
};

#endif