#include "utils.hpp" 
#include <windows.h>
#include <winuser.h>
bool set_clipboard(std::string text){
    // 1. Open Clipboard
    if (!OpenClipboard(NULL)) {
        return false;
    }

    // 2. Empty Clipboard
    EmptyClipboard();

    // 3. Allocate Global Memory
    size_t size = strlen(text.c_str()) + 1;
    HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, size);

    // 4. Lock Memory and 5. Copy Data
    if (hGlob != NULL) {
        memcpy(GlobalLock(hGlob), text.c_str(), size);
        GlobalUnlock(hGlob);

        // 6. Set Clipboard Data
        SetClipboardData(CF_TEXT, hGlob);
    }

    // 7. Close Clipboard
    CloseClipboard();
    return true;
}

void disable_terminal(){
ShowWindow(GetConsoleWindow(), SW_HIDE);
}