#pragma once
namespace litw {
    const int mouse_exiter_raw_code = 42069;
    enum class InputType {
        None,
        ArrowUp,
        ArrowDown,
        ArrowLeft,
        ArrowRight,
        Num0,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        Enter,
        Space,
        Escape,
        Tab,
        F1,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        Q, W, E, R, T, Y, U, I, O, P,
        A, S, D, F, G, H, J, K, L,
        Z, X, C, V, B, N, M,
        MouseMove,
        MouseLeftDown,
        MouseLeftUp,
        MouseRightDown,
        MouseRightUp
    };
    InputType GetInput();
    int readKey();
    int getMouseX();
    int getMouseY();
}