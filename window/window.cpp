#include "window.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>

window::window() {

}

window::~window() {
    if (m_window)
        glfwDestroyWindow(m_window);

	glfwTerminate();
}

bool window::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}

bool window::create() {

	if (!glfwInit()) {
		std::cerr << "Failed to initialise GLFW\n";
		return false;
	}

    m_window = glfwCreateWindow(
        1280,
        720,
        "My Engine",
        nullptr,
        nullptr
    );

    if (!m_window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);

    glfwSetWindowUserPointer(m_window, this);

    glfwSetFramebufferSizeCallback(
        m_window,
        [](GLFWwindow* window, int width, int height) {
            auto* self = static_cast<class window*>(
                glfwGetWindowUserPointer(window)
                );

            if (!self) {
                return;
            }

            self->m_framebufferWidth = width;
            self->m_framebufferHeight = height;

            if (width > 0 && height > 0) {
                glViewport(0, 0, width, height);
            }
        }
    );

    glfwGetFramebufferSize(
        m_window,
        &m_framebufferWidth,
        &m_framebufferHeight
    );

    if (!gladLoadGL(glfwGetProcAddress))
    {
        glfwDestroyWindow(m_window);
        glfwTerminate();
        return false;
    }

    return true;

}

void window::update()
{
    glfwSwapBuffers(m_window);
    glfwPollEvents();
}