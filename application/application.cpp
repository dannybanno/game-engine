
#include "application.h"

#include <chrono>
#include <iostream>
#include <numbers>
#include <vector>

#include <GLFW/glfw3.h>

void Application::start() {

    // Initialise window
    if (!getWindow().create()) {
        std::cerr << "Couldn't create window\n";
        return;
    }

    int framebufferWidth = 0;
    int framebufferHeight = 0;

    glfwGetFramebufferSize(
        getWindow().getNativeWindow(),
        &framebufferWidth,
        &framebufferHeight
    );

    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight
    );

    getScene().getCamera().setViewportSize(
        framebufferWidth,
        framebufferHeight
    );

    // Initialise scene and rendering
    Scene& scene = getScene();
    scene.init();

    Input input;
    Application::setInputSys(input);


    std::vector<float> triVerts{
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.0f,  0.5f
    };

    std::vector<float> recVerts{
        // Triangle 1
        -0.5f,  0.5f,
         0.5f,  0.5f,
         0.5f, -0.5f,

         // Triangle 2
         -0.5f,  0.5f,
          0.5f, -0.5f,
         -0.5f, -0.5f
    };

    const Mesh triangle(triVerts);
    const Mesh rectangle(recVerts);

    const int triangleID = scene.addMesh(triangle);
    const int rectangleID = scene.addMesh(rectangle);

    // ==========================================
    // Entity Creation
    // ==========================================

    scene.createEntity("Danny", rectangleID);

    scene.getCamera().setPosition(0.f, 0.0f);


    Entity& entity = scene.getEntityByID(1);
    Transform& transform = entity.getTransform();

    // ==========================================
    // Model Transformation Example
    // ==========================================

    // Entity transformation
    transform.setTransformXY(0.0, 0.0);
    transform.setRotation(0.0f);
    transform.setScale(200.0f, 100.0f);

    // Camera transformation
    scene.getCamera().setPosition(0.0f, 0.0f);
    scene.getCamera().setZoom(2.0f);

    // Transform generates:
    // Model = Translation * Rotation * Scale

    // ==========================================
    // Main Loop
    // ==========================================

    using clock = std::chrono::steady_clock;
    m_lastTime = clock::now();

    Application::setAppState(true);

    while (!getWindow().shouldClose()) {
        Application::update();
        getWindow().update();
    }

    Application::stop();
}

void Application::update() {

    using clock = std::chrono::steady_clock;

    // Calculate delta time
    const auto currentTime = clock::now();

    float deltaTime =
        std::chrono::duration<float>(
            currentTime - m_lastTime
        ).count();

    m_lastTime = currentTime;

    if (deltaTime > 0.05f) {
        deltaTime = 0.05f;
    }

    Scene& scene = getScene();

    // ==========================================
    // Entity Update
    // ==========================================

    Entity& entity = scene.getEntityByID(1);

    entity.setVelocityX(0.0);

    // ==========================================
    // Scene Update & Render
    // ==========================================

    const int width = getWindow().getFramebufferWidth();
    const int height = getWindow().getFramebufferHeight();

    if (width > 0 && height > 0) {
        scene.getCamera().setViewportSize(width, height);
    }

    scene.Render();

    scene.Update(deltaTime);
    scene.Render();
}

void Application::stop() {
    Application::setAppState(false);
}
