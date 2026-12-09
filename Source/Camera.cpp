#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>


Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // TODO: Set the ray origin.
	ray.origin = m_eye;

    // TODO: Calculate the ray direction.
	glm::vec3 viewportPoint = m_lowerLeft - (m_horizontal * uv.x) - (m_vertical * uv.y);

    ray.direction = viewportPoint - ray.origin ;

    return ray;
}

void Camera::CalculateViewport()
{
    // TODO: Calculate the viewport dimensions.
    float viewportHeight = 2.0f;
	float viewportWidth = viewportHeight * m_aspectRatio;

    // TODO: Calculate the horizontal viewport vector.
	m_horizontal = glm::vec3(m_right.x * viewportWidth, 0, 0);

    // TODO: Calculate the vertical viewport vector.
	m_vertical = glm::vec3(0, m_up.y * viewportHeight, 0);

    // TODO: Calculate the lower-left viewport position.
	glm::vec3 center = m_eye + m_forward;
	m_lowerLeft = center + m_vertical * 0.5f - m_horizontal * 0.5f;
}