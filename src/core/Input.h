#ifndef BATTLEZONE_INPUT_H
#define BATTLEZONE_INPUT_H

#include <SDL2/SDL.h>
#include <unordered_map>

namespace BattleZone {

class Input {
public:
    Input();

    // Update input state (call once per frame before polling events)
    void update();

    // Process SDL event
    void processEvent(const SDL_Event& event);

    // Keyboard state queries
    bool isKeyPressed(SDL_Keycode key) const;
    bool isKeyJustPressed(SDL_Keycode key) const;
    bool isKeyJustReleased(SDL_Keycode key) const;

    // Mouse state queries
    bool isMouseButtonPressed(int button) const;
    void getMousePosition(int& x, int& y) const;
    void getMouseDelta(int& dx, int& dy) const;

    // Mouse capture for FPS-style camera
    void setMouseCaptured(bool captured);
    bool isMouseCaptured() const { return m_mouseCaptured; }

private:
    // Current and previous frame key states
    std::unordered_map<SDL_Keycode, bool> m_currentKeys;
    std::unordered_map<SDL_Keycode, bool> m_previousKeys;

    // Mouse state
    int m_mouseX;
    int m_mouseY;
    int m_mouseDeltaX;
    int m_mouseDeltaY;
    int m_previousMouseX;
    int m_previousMouseY;
    bool m_mouseCaptured;
    std::unordered_map<int, bool> m_mouseButtons;
};

}

#endif // BATTLEZONE_INPUT_H
