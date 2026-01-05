#include "pt_getter.hpp"
#include <Windows.h>
#include <stdexcept>
#include <windef.h>
#include <winuser.h>
#include <iostream>

pt_getter::pt_getter(){
    HDC hdc = GetDC(NULL);
    if (hdc == NULL) throw std::runtime_error("failed to startd hdc");
    ptr = hdc;
}

pt_getter::~pt_getter(){
// 4. Release the device context
    ReleaseDC(NULL, (HDC)ptr);
}

void pt_getter::get() {
        POINT pt;
        GetCursorPos(&pt);
        // std::cout << pt.x << " " << pt.y << std::endl;
        x = pt.x;
        y = pt.y;
        HDC hdc = (HDC)ptr;
    
    // 2. Get the color at the specific point
    COLORREF color = GetPixel(hdc, x, y);

    // 3. Extract RGB values
    red = GetRValue(color);
    green = GetGValue(color);
    blue = GetBValue(color);
    mouse_pressed = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) or (GetAsyncKeyState(VK_MBUTTON) & 0x8000) or (GetAsyncKeyState(VK_RBUTTON) & 0x8000);
    shift_pressed =  (GetAsyncKeyState(VK_SHIFT) & 0x8000);
//     std::cout << "Color at (" << x << "," << y << "): "
//               << "R:" << red << " G:" << green << " B:" << blue << std::endl;
}
