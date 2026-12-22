// MATCH: exact
// Oracle function at virtual address 0x0044f6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f70;
extern int (*DAT_00695f04)();
extern unsigned int DAT_006973c0;
extern unsigned int DAT_00715078;
extern unsigned int DAT_00717610;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_00450620(void);

void FUN_0044f6e0(void)
{
    DAT_00690a00 = DAT_00690a00 & 0xfffffffb;
    ReleaseCapture();
    if ((DAT_00715078 != 0) || (DAT_00717610 == 9999)) {
    }
    else {
        FUN_0044eb90(DAT_00717610, 0);
        if ((FUN_0044fce0() == DAT_00717610) &&
            (((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) != 8 &&
            (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) != 0x10)) ||
            (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)))) {
            DAT_006973c0 = 4;
            (*DAT_00695f04)();
        }
        FUN_00450620();
        DAT_00717610 = 9999;
        DAT_00690a00 = DAT_00690a00 & 0xfd;
    }
}
