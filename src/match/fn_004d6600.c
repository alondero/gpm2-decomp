// MATCH: exact
// Oracle function at virtual address 0x004d6600.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005c948c;
extern unsigned int DAT_005c94d0;
int show_main_page(void);

void close_tag_page(void)
{
    if (DAT_005c948c != 0) {
    }

    DAT_005c948c = 0;
    if (DAT_005c94d0 != 0) {
        if (KillTimer((HWND)0x0, DAT_005c94d0) != 0) {
            DAT_005c94d0 = 0;
        }
    }
    show_main_page();
}
