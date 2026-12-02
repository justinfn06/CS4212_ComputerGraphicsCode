#pragma once

struct GLFWwindow;

class Window
{
public:
    Window(int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    GLFWwindow* get() const;

private:
    GLFWwindow* handle = nullptr;
};