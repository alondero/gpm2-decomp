// MATCH: exact
// Oracle function at virtual address 0x0044f520.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f91;
extern int (*DAT_00695f04)();
extern unsigned int DAT_006973c0;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_00715078;
extern unsigned int DAT_00717610;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_004505d0(void);
int FUN_0046f490(int param_1);

void FUN_0044f520(void)
{
    int selected;

    DAT_00690a00 = DAT_00690a00 | 4;
    if (((DAT_00715078 == 0) && (DAT_00717610 == 9999)) ||
        ((DAT_00717610 != 9999 && (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)))) {
        DAT_00717610 = FUN_0044fce0();
        if (DAT_00717610 != 9999) {
            if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 4) ||
                (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 0xb)) {
                (*DAT_00695f04)();
                DAT_00717610 = 9999;
            }
            else if (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 3) {
                if (((&DAT_00692f91)[DAT_00717610 * 0x40] & 4) == 4) {
                    selected = DAT_00717610;
                    DAT_00717610 = 0xfffffffe;
                    (*DAT_00695f04)();
                    DAT_00717610 = selected;
                }
                FUN_0046f490(DAT_00717610);
            }
            else if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 9) ||
                (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)) {
                DAT_006973c0 = 5;
                DAT_00690a00 = DAT_00690a00 | 1;
                (*DAT_00695f04)();
                DAT_00690a00 = DAT_00690a00 & 0xfffffffe;
            }
            else {
                FUN_0044eb90(DAT_00717610, 0x40);
                if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 8) ||
                    (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 0x10)) {
                    FUN_004505d0();
                }
            }
        }
        if (DAT_00717610 != 9999) {
            SetCapture(DAT_00713d40);
        }
    }
}
