// MATCH: exact
// Oracle function at virtual address 0x0040d810.

extern char DAT_006dd4f8;
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_00407d40();

void FUN_0040d810(int param_1, int param_2, int param_3, char param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006dd4f8;
    _f.local_8 = param_2;
    if (param_5 == 0) {
        param_5 = 0x280;
    }
    _f.local_c = 4;
    DAT_006dd4f8 = param_4;
    if ((param_6 & 2) != 0) {
        FUN_004039a0(param_1, param_2 - FUN_00407d40(param_1, 9), param_3, 9);
        return;
    }
    else {
        if ((param_6 & 4) != 0) {
            FUN_00403d00(param_1, param_2, param_3, 9);
            return;
        }
    }
    FUN_004039a0(param_1, param_2, param_3, 9);
    return;
}
