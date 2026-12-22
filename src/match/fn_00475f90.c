// MATCH: exact
// Oracle function at virtual address 0x00475f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void make_research_pen(int param_1, int param_2)
{
    int local_cache;
    local_cache = (int)(0x78 / (int)param_2) * param_1;
    if (local_cache < 10) {
        CreatePen(0, 1, 0xd0d4f);
        return;
    }
    else if (local_cache < 0x14) {
        CreatePen(0, 1, 0x81c70);
        return;
    }
    else if (local_cache < 0x1e) {
        CreatePen(0, 1, 0x80f80);
        return;
    }
    else if (local_cache < 0x28) {
        CreatePen(0, 1, 0xd1c96);
        return;
    }
    else if (local_cache < 0x32) {
        CreatePen(0, 1, 0x81cb0);
        return;
    }
    else if (local_cache < 0x3c) {
        CreatePen(0, 1, 0x833b3);
        return;
    }
    else if (local_cache < 0x46) {
        CreatePen(0, 1, 0xd17cf);
        return;
    }
    else if (local_cache < 0x50) {
        CreatePen(0, 1, 0x830d4);
        return;
    }
    else if (local_cache < 0x5a) {
        CreatePen(0, 1, 0x1454f0);
        return;
    }
    else if (local_cache < 100) {
        CreatePen(0, 1, 0x3057fa);
        return;
    }
    else if (local_cache < 0x6e) {
        CreatePen(0, 1, 0x176bf2);
        return;
    }
    else {
        CreatePen(0, 1, 0x148ff2);
        return;
    }
}
