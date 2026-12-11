#pragma once
#include <glm/glm.hpp>
#include <memory>

struct Ray
{
public:
    glm::vec3 origin;
    glm::vec3 direction;

    Ray() = default;
    Ray(glm::vec3 origin, glm::vec3 direction) :
        origin{ origin },
        direction{ direction } 
    {}

    const glm::vec3 At(float t) const { return origin + direction * t; }
    const glm::vec3 operator * (float t) const { return origin + direction * t; }
};

struct HitRecord
{
	glm::vec3 point;
    glm::vec3 normal;
    float t;
    
    std::shared_ptr<class Material> material;
};

