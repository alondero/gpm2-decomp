// MATCH: exact
// Oracle function at virtual address 0x00404f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dc7f0;
extern unsigned int DAT_006e5714;
extern unsigned int DAT_006e5718;
extern unsigned int _DAT_006dfb08;
int FUN_00408fa0(char *param_1);

void FUN_00404f90(int param_1, int param_2, int param_3, int param_4)
{
    int local_c;
    int local_8;

    param_3 = param_3 - 2;
    param_4 = param_4 - 2;
    _DAT_006dfb08 = 0;
    DAT_006e5714 = param_1;
    DAT_006e5718 = param_2;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    DAT_006e5714 = DAT_006e5714 + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
    for (local_c = 0; local_c < param_4; local_c = local_c + 1) {
        _DAT_006dfb08 = 3;
        DAT_006e5714 = param_1;
        DAT_006e5718 = DAT_006e5718 + 8;
        FUN_00408fa0(&DAT_006dc7f0);
        _DAT_006dfb08 = 4;
        for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
            DAT_006e5714 = DAT_006e5714 + 0x10;
            FUN_00408fa0(&DAT_006dc7f0);
        }
        _DAT_006dfb08 = 5;
        DAT_006e5714 = DAT_006e5714 + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 6;
    DAT_006e5714 = param_1;
    DAT_006e5718 = DAT_006e5718 + 8;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = 7;
    for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 8;
    DAT_006e5714 = DAT_006e5714 + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
}
