// MATCH: exact
// Oracle function at virtual address 0x0044ad40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e8ef0;
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_0044ad40(int param_1, int param_2, unsigned int param_3)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } f;

    if (DAT_006e8ef0 == '\n') {
        f.local_10 = (&DAT_006e5724)[param_1 * 0x10] - 2;
        f.local_14 = (&DAT_006e5728)[param_1 * 0x10] - 2;
        f.local_8 = (&DAT_006e572c)[param_2 * 0x10] - ((&DAT_006e5724)[param_1 * 0x10] - 2);
        f.local_c = *(int *)(&DAT_006e5730 + param_2 * 0x40) - ((&DAT_006e5728)[param_1 * 0x10] - 2);
    }
    else {
        f.local_10 = *(int *)(&DAT_00692f74 + param_1 * 0x40) - 2;
        f.local_14 = *(int *)(&DAT_00692f78 + param_1 * 0x40) - 2;
        f.local_8 = *(int *)(&DAT_00692f7c + param_2 * 0x40) -
            (*(int *)(&DAT_00692f74 + param_1 * 0x40) - 2);
        f.local_c = *(int *)(&DAT_00692f80 + param_2 * 0x40) -
            (*(int *)(&DAT_00692f78 + param_1 * 0x40) - 2);
    }
    if ((param_3 & 2) != 0) {
        param_3 = param_3 & 0xfffffffd;
        if (DAT_006e8ef0 == '\n') {
            f.local_8 = (&DAT_006e572c)[param_2 * 0x10] <= (&DAT_006e572c)[param_1 * 0x10] ?
                (&DAT_006e572c)[param_1 * 0x10] : (&DAT_006e572c)[param_2 * 0x10];
            f.local_c = *(int *)(&DAT_006e5730 + (param_2 + 0) * 0x40) <= *(int *)(&DAT_006e5730 + param_1 * 0x40) ?
                *(int *)(&DAT_006e5730 + param_1 * 0x40) : *(int *)(&DAT_006e5730 + (param_2 + 0) * 0x40);
        }
        else {
            f.local_8 = *(int *)(&DAT_00692f7c + param_2 * 0x40) <= *(int *)(&DAT_00692f7c + param_1 * 0x40) ?
                *(int *)(&DAT_00692f7c + param_1 * 0x40) : *(int *)(&DAT_00692f7c + param_2 * 0x40);
            f.local_c = *(int *)(&DAT_00692f80 + param_2 * 0x40) <= *(int *)(&DAT_00692f80 + param_1 * 0x40) ?
                *(int *)(&DAT_00692f80 + param_1 * 0x40) : *(int *)(&DAT_00692f80 + param_2 * 0x40);
        }
        f.local_8 = f.local_8 - f.local_10;
        f.local_c = f.local_c - f.local_14;
    }
    FUN_0044af20(f.local_10, f.local_14, f.local_8, f.local_c, param_3);
}
