// MATCH: exact
// Oracle function at virtual address 0x004e5540.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define qsort qsort_hidden
#include <windows.h>
#undef memmove
#undef qsort

extern char DAT_005be7c0;
extern short DAT_005beb80;
extern char s_records_dat_0071abd4[];
unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3);
unsigned int FUN_004e5610();
int memmove();
int qsort();

void FUN_004e5540(int param_1)
{
    int index;

    if ((int)(&DAT_005be7c0 + 0) + 0x384 != param_1) {
        memmove((int)(&DAT_005be7c0 + 0) + 0x384, param_1, 0x3c);
    }
    qsort(&DAT_005be7c0, 0x10, 0x3c, FUN_004e5610);
    param_1 = (int)&DAT_005be7c0;
    for (index = 0; index < 0xf; index = index + 1) {
        if ((unsigned int)(unsigned char)*(char *)(param_1 + 0x3a) != 0) {
            *(char *)(param_1 + 0x3a) = 0;
            if ((int)DAT_005beb80 < 0xf) {
                ++DAT_005beb80;
            }
        }
        else {
            param_1 = param_1 + 0x3c;
        }
    }
    FUN_00403510(s_records_dat_0071abd4, &DAT_005be7c0, 0x3c2);
}
