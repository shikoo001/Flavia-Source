#pragma once
#include <Windows.h>

namespace ZeroGUI
{
    namespace Input
    {
        inline bool mouseDown[5] = {};
        inline bool mouseDownAlready[256] = {};
        inline bool keysDown[256] = {};
        inline bool keysDownAlready[256] = {};

        inline bool IsAnyMouseDown()
        {
            for (int i = 0; i < 5; i++)
                if (mouseDown[i]) return true;
            return false;
        }

        inline bool IsMouseClicked(int button, int element_id, bool repeat)
        {
            if (mouseDown[button])
            {
                if (!mouseDownAlready[element_id])
                {
                    mouseDownAlready[element_id] = true;
                    return true;
                }
                if (repeat) return true;
            }
            else
            {
                mouseDownAlready[element_id] = false;
            }
            return false;
        }

        inline bool IsKeyPressed(int key, bool repeat)
        {
            if (keysDown[key])
            {
                if (!keysDownAlready[key])
                {
                    keysDownAlready[key] = true;
                    return true;
                }
                if (repeat) return true;
            }
            else
            {
                keysDownAlready[key] = false;
            }
            return false;
        }

        inline void Handle()
        {
            mouseDown[0] = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
            mouseDown[1] = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
            mouseDown[2] = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
        }
    }
}