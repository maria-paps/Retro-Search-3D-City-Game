#ifndef PAVEMENT_H
#define PAVEMENT_H

#include <glm/glm.hpp>
#include <common/model.h>

class Drawable;

class Pavement {
public:
    float l;
    glm::vec3 x;
    glm::mat4 modelMatrix;

    Pavement(glm::vec3 pos, float length, float depth); 

    ~Pavement();

    void draw(unsigned int drawable = 0);
    void update();

    glm::vec3 getPosition();

private:
    Drawable* pavement; 
    float d;        
};

#endif