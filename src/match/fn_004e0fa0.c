// MATCH: exact
// Oracle function at virtual address 0x004e0fa0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned char DAT_005c80fa;
extern unsigned char DAT_005c8100;
extern short DAT_006dc7e0;
extern unsigned char DAT_00715008;
extern unsigned char DAT_00716122;
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004e1190(char *param_1);
int strcat();
int strcpy();

unsigned int
FUN_004e0fa0(LPCSTR param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5)
{
    char gg [100];
    char *ww;
    UINT jj;
    int mm;
    HFILE pp;

    switch (DAT_005c80fa) {
    case 0x25:
    case 0x26:
    case 0x27:
        DAT_005c8100 = 0;
        break;
    default:
        FUN_00403340(param_1, &DAT_005c8100, 5000);
        pp = _lopen(param_1, 0);
        if (pp == -1) {
            strcpy(gg, &DAT_00715008);
            strcat(gg, param_1);
            pp = _lopen(gg, 0);
            if (pp == -1) {
                return 0;
            }
        }
        jj = _lread(pp, &DAT_005c8100, 5000);
        _lclose(pp);
        ww = &DAT_005c8100;
        for (mm = 0; mm < ((int)jj + 0); mm = mm + 1) {
            if (*ww == '\r') {
                *ww++ = ' ';
            }
            else if (*ww == '\n') {
                *ww++ = '~';
            }
            else if (*ww == 26) break;
            else ww++;
        }
        *ww = 0;
        break;
    }
    switch (DAT_005c80fa) {
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        break;
    default:
        *(unsigned int *)(&DAT_00716122 + DAT_006dc7e0 * 4) |= 1 << (DAT_005c80fa - 0x14);
    }
    FUN_004e1190(&DAT_005c8100);
    return FUN_00406de0(&DAT_005c8100, param_2, param_3, param_4, param_5);
}
