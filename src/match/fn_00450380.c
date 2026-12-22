// MATCH: exact
// Oracle function at virtual address 0x00450380.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define tolower tolower_hidden
#include <windows.h>
#undef strcpy
#undef tolower

extern int unused_0;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned char DAT_00692f84;
extern unsigned char DAT_00692f88;
extern unsigned char DAT_00692f8c;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692fa0;
extern unsigned char DAT_00692fa4;
extern unsigned char DAT_00692fa8;
extern unsigned char DAT_00692fac;
int FUN_00404210(unsigned char param_1);
int strcpy();
int tolower();

void FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6)
{
    struct {
        int width;
        int total;
        char *cursor;
    } local;

    local.total = 0;
    local.width = *(int *)(&DAT_00692f7c + param_1 * 0x40) - *(int *)(&DAT_00692f74 + param_1 * 0x40);
    local.cursor = param_2;
    *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) = param_6;
    if (((param_3 != 0) && (param_4 != 0)) && ((param_3 & 0x4000) == 0)) {
        param_3 = tolower((int)param_2[param_4 - 1]);
    }
    *(unsigned int *)(&DAT_00692f88 + param_1 * 0x40) = param_3;
    *(unsigned int *)(&DAT_00692fa0 + param_1 * 0x40) = 0;
    *(unsigned int *)(&DAT_00692fa4 + param_1 * 0x40) = 0;
    if (local.cursor != (char *)0x0) {
        while (*local.cursor != 0) {
            param_4 = param_4 - 1;
            if (param_4 == 0) {
                *(int *)(&DAT_00692fa0 + param_1 * 0x40) = FUN_00404210(*local.cursor) - 1;
                *(int *)(&DAT_00692fa4 + param_1 * 0x40) = local.total;
            }
            local.total = local.total + FUN_00404210(*local.cursor++);
        }
    }
    *(int *)(&DAT_00692f8c + param_1 * 0x40) =
        (*(int *)(&DAT_00692f74 + param_1 * 0x40) * 1) + ((local.width - local.total) >> 1);
    *(int *)(&DAT_00692f84 + param_1 * 0x40) = param_5;
    if (*(int *)(&DAT_00692f84 + param_1 * 0x40) != 0) {
        if ((*(int *)(&DAT_00692f70 + param_1 * 0x40) != -0x8000) &&
            (*(int *)(&DAT_00692f70 + param_1 * 0x40) != 0x11)) {
            *(int *)(&DAT_00692f7c + param_1 * 0x40) = *(int *)(&DAT_00692f74 + param_1 * 0x40) + 0x3c;
            *(int *)(&DAT_00692f80 + param_1 * 0x40) = *(int *)(&DAT_00692f78 + param_1 * 0x40) + 0x2c;
            *(int *)(&DAT_00692fa8 + param_1 * 0x40) = *(int *)(&DAT_00692f74 + param_1 * 0x40) + 0x3c;
        }
        if (param_5 < 0) {
            *(int *)(&DAT_00692f90 + param_1 * 0x40) = param_5;
            *(int *)(&DAT_00692f94 + param_1 * 0x40) = param_5 - 1;
        }
        else {
            *(int *)(&DAT_00692f90 + param_1 * 0x40) = param_5 - 1;
            *(int *)(&DAT_00692f94 + param_1 * 0x40) = param_5;
        }
        *(unsigned int *)(&DAT_00692f84 + param_1 * 0x40) = 1;
    }
    strcpy(&DAT_00690a10 + param_1 * 0x32, param_2);
}
