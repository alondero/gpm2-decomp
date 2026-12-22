// MATCH: exact
// Oracle function at virtual address 0x004edd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b03e4;
extern int (*DAT_005b047c)();
extern unsigned int main_window;
extern unsigned int DAT_0071b1cc;
int FUN_004ee530(void);

void stop_movie(int run_callback)
{
    if (DAT_0071b1cc != 0) {
        KillTimer(main_window, 0x1f);
        _lclose(DAT_005b03e4);
        DAT_0071b1cc = 0;
    }
    FUN_004ee530();
    if (run_callback != 0) {
        (*DAT_005b047c)();
    }
}
