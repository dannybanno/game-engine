

struct GLFWwindow;

class window {

private:
    GLFWwindow* m_window = nullptr;

    int m_framebufferWidth{ 0 };
    int m_framebufferHeight{ 0 };

public:
    window();
    ~window();

    bool create();
    void update();

    bool shouldClose() const;

    [[nodiscard]] GLFWwindow* getNativeWindow() const {
        return m_window;
    }

    int getFramebufferWidth() const {
        return m_framebufferWidth;
    }

    int getFramebufferHeight() const {
        return m_framebufferHeight;
    }

};