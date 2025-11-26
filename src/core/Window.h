#ifndef BATTLEZONE_WINDOW_H
#define BATTLEZONE_WINDOW_H

#include <SDL2/SDL.h>
#include <string>

namespace BattleZone {

class Window {
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    // Disable copy
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool init();
    void shutdown();
    void swapBuffers();
    bool shouldClose() const { return m_shouldClose; }
    void setShouldClose(bool close) { m_shouldClose = close; }

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    SDL_Window* getSDLWindow() { return m_window; }

private:
    std::string m_title;
    int m_width;
    int m_height;
    bool m_shouldClose;

    SDL_Window* m_window;
    SDL_GLContext m_glContext;
};

}

#endif // BATTLEZONE_WINDOW_H
