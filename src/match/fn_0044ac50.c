// MATCH: exact
// Oracle function at virtual address 0x0044ac50.

extern int DAT_00692f6c;
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f9c[];
extern int DAT_006dfb08;
extern int DAT_006f7378;
extern int FUN_004097f0();
extern int FUN_0044d6a0();

void FUN_0044ac50(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = *(int *)(DAT_00692f74 + (param_1 << 6));
    _f.local_c = *(int *)(DAT_00692f78 + (param_1 << 6));
    _f.local_4 = *(int *)(DAT_00692f9c + (param_1 << 6)) * 2;
    DAT_006dfb08 = _f.local_4;
    if (DAT_006dfb08 < 0) {
        DAT_006dfb08 += 2;
        DAT_006dfb08 = -DAT_006dfb08;
    }
    if ((param_2 & 0x40) != 0) {
    }
    else {
        DAT_006dfb08++;
    }
    if (_f.local_4 >= 0) {
        FUN_004097f0(DAT_006dfb08, _f.local_8, _f.local_c, 0x3c, 0x2c, DAT_00692f6c);
    }
    else {
        FUN_004097f0(DAT_006dfb08, _f.local_8, _f.local_c, 0x3c, 0x2c, DAT_006f7378);
    }
    if ((param_2 & 2) != 0) {
        FUN_0044d6a0(_f.local_8, _f.local_c, 0x3c, 0x2c);
    }
}
