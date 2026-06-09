#include <windows.h>

#if defined(_MSC_VER)

extern "C" void WINAPI QuickMate_GetSystemTimePreciseAsFileTime(LPFILETIME fileTime) {
    GetSystemTimeAsFileTime(fileTime);
}

extern "C" void (WINAPI* __imp_GetSystemTimePreciseAsFileTime)(LPFILETIME) =
    QuickMate_GetSystemTimePreciseAsFileTime;

#endif
