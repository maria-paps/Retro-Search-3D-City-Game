#ifndef LOCK_H
#define LOCK_H

#include <glm/glm.hpp>
#include <common/model.h>

class Drawable;

class Lock {
public:
    float s;
    glm::vec3 x;
    glm::mat4 modelMatrix;

    Lock(glm::vec3 pos, float size);

    ~Lock();

    void draw(unsigned int drawable = 0);
    void update();

    glm::vec3 getPosition();

private:
    Drawable* lock;
};

#endif