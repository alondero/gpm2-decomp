// MATCH: exact
// Oracle function at virtual address 0x004ded40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern unsigned char DAT_00692f9c;
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_004a3d80(void);
int FUN_004d71a0();

void FUN_004ded40(void)
{
    int local_8;

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (local_8 >= 100) {
            FUN_00450ad0();
        }
        else {
            if (DAT_006e8ef0 == '\n') {
                DAT_0069c998 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
            }
            else {
                DAT_0069c998 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
            }
            DAT_0069c994 = 2;
            *(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)((unsigned int *)(&DAT_006b65f0 + DAT_0069c998 * 0x94));
            FUN_004a3d80();
        }
        break;
    }
}
