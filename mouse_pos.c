

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static volatile BOOL g_running = TRUE;

BOOL WINAPI CtrlHandler(DWORD ctrlType) {
    switch (ctrlType) {
        case CTRL_C_EVENT:
        case CTRL_BREAK_EVENT:
        case CTRL_CLOSE_EVENT:
            g_running = FALSE;
            return TRUE; // handled
        default:
            return FALSE;
    }
}

int main(int argc, char** argv) {
    DWORD interval_ms = 50; // default ~20 Hz
    if (argc >= 2) {
        unsigned long tmp = strtoul(argv[1], NULL, 10);
        if (tmp > 0 && tmp < 100000) interval_ms = (DWORD)tmp;
    }

    SetConsoleCtrlHandler(CtrlHandler, TRUE);
    setvbuf(stdout, NULL, _IONBF, 0);
    printf("Polling every %lu ms. Press Ctrl+C to exit.\n", interval_ms);

    POINT pt;
    while (g_running) {
        if (GetCursorPos(&pt)) {
            printf("\r(x, y) = (%ld, %ld)   ", pt.x, pt.y);
        } else {
            printf("\rGetCursorPos failed (error %lu)   ", GetLastError());
        }
        Sleep(interval_ms);
    }
    printf("\nGoodbye.\n");
    return 0;
}
