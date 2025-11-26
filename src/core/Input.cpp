#include "core/Input.h"

namespace BattleZone {

Input::Input()
    : m_mouseX(0)
    , m_mouseY(0)
    , m_mouseDeltaX(0)
    , m_mouseDeltaY(0)
    , m_previousMouseX(0)
    , m_previousMouseY(0)
    , m_mouseCaptured(false)
{
}

void Input::update() {
    // Copy current state to previous state
    m_previousKeys = m_currentKeys;

    // Update mouse delta
    m_previousMouseX = m_mouseX;
    m_previousMouseY = m_mouseY;
    SDL_GetMouseState(&m_mouseX, &m_mouseY);

    if (m_mouseCaptured) {
        m_mouseDeltaX = m_mouseX - m_previousMouseX;
        m_mouseDeltaY = m_mouseY - m_previousMouseY;
    } else {
        m_mouseDeltaX = 0;
        m_mouseDeltaY = 0;
    }
}

void Input::processEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        m_currentKeys[event.key.keysym.sym] = true;
    }
    else if (event.type == SDL_KEYUP) {
        m_currentKeys[event.key.keysym.sym] = false;
    }
    else if (event.type == SDL_MOUSEBUTTONDOWN) {
        m_mouseButtons[event.button.button] = true;
    }
    else if (event.type == SDL_MOUSEBUTTONUP) {
        m_mouseButtons[event.button.button] = false;
    }
}

bool Input::isKeyPressed(SDL_Keycode key) const {
    auto it = m_currentKeys.find(key);
    return (it != m_currentKeys.end()) && it->second;
}

bool Input::isKeyJustPressed(SDL_Keycode key) const {
    auto current = m_currentKeys.find(key);
    auto previous = m_previousKeys.find(key);

    bool currentPressed = (current != m_currentKeys.end()) && current->second;
    bool previousPressed = (previous != m_previousKeys.end()) && previous->second;

    return currentPressed && !previousPressed;
}

bool Input::isKeyJustReleased(SDL_Keycode key) const {
    auto current = m_currentKeys.find(key);
    auto previous = m_previousKeys.find(key);

    bool currentPressed = (current != m_currentKeys.end()) && current->second;
    bool previousPressed = (previous != m_previousKeys.end()) && previous->second;

    return !currentPressed && previousPressed;
}

bool Input::isMouseButtonPressed(int button) const {
    auto it = m_mouseButtons.find(button);
    return (it != m_mouseButtons.end()) && it->second;
}

void Input::getMousePosition(int& x, int& y) const {
    x = m_mouseX;
    y = m_mouseY;
}

void Input::getMouseDelta(int& dx, int& dy) const {
    dx = m_mouseDeltaX;
    dy = m_mouseDeltaY;
}

void Input::setMouseCaptured(bool captured) {
    m_mouseCaptured = captured;
    if (captured) {
        SDL_SetRelativeMouseMode(SDL_TRUE);
        SDL_GetMouseState(&m_previousMouseX, &m_previousMouseY);
    } else {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
}

}
