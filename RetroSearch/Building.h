#ifndef BUILDING_H
#define BUILDING_H

#include <glm/glm.hpp>
#include <common/model.h>

class Drawable;

class Building {
public:
    float l;
    float h;
    float d;
    glm::vec3 x;
    glm::mat4 modelMatrix;


    Building(glm::vec3 pos, float length, float height, float depth); 

    ~Building();

    void draw(unsigned int drawable = 0);
    void update();

    glm::vec3 getPosition();

    
private:
    Drawable* cube; 
    
};

#endif