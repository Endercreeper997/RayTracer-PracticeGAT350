#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"

#include <cstdlib>



int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }
    // Camera setup

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    float aspectRatio = static_cast<float>(framebuffer.GetWidth() / framebuffer.GetHeight());
    Camera camera(aspectRatio);
	Scene scene;
    

    
    // Spheres
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -3.5, 0, -3 },
        0.5f,
        glm::vec3{ 1, 0, 0 }
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -4, 0, -4 },
        1.2f,
        glm::vec3{ 0, 1, 0 }
    ));

    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -6, 0, -3 },
        0.7f,
        glm::vec3{ 0, 0, 1 }
    ));


    // main loop
    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        //framebuffer.Clear();

                 
        // render the scene into the framebuffer.
        scene.Render(framebuffer, camera);

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}