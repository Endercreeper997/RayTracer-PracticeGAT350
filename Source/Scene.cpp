#include "Scene.h"


void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            // TODO: Convert pixel coordinates to UV coordinates.
            float u = (x + 0.5f) / framebuffer.GetWidth();
            float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
            glm::vec2 uv(u, v);

            // TODO: Generate a ray using the camera.
            Ray uvRay = camera.GetRay(uv);

            // TODO: Calculate the color returned by the ray.
            glm::vec3 color = GetSkyColor(uvRay);

            // TODO: Set the framebuffer pixel to the color.
            framebuffer.SetPixel(x, y, color);
        }
    }
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 rayNormal = glm::normalize(ray.direction);

	float t = (rayNormal.y + 1.0f) * 0.5f;

	glm::vec3 color = glm::mix(m_skyTop, m_skyBottom, t);

	return color;
}
