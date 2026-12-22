// MATCH: exact
// Oracle function at virtual address 0x00449fb0.

extern int DAT_006be738;
extern int DAT_006be744;
extern int DAT_006dc704;
extern int DAT_006e8eec;
extern int DAT_006f7374;
extern char DAT_00717420[];
extern char DAT_00717424[];
extern char DAT_00717428[];
extern char DAT_0071742c[];
extern char DAT_00717430[];
extern char DAT_00717434[];
extern char DAT_00717438[];
extern char DAT_0071743c[];
extern int FUN_00405f00();

void FUN_00449fb0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006e8eec;
    _f.local_8 = DAT_006be744;
    DAT_006e8eec = 0;
    DAT_006be744 = 0;
    DAT_006dc704 = DAT_006be738;
    DAT_006f7374 = DAT_006dc704;
    if ((param_1 & 1) != 0 || (param_1 & 4) != 0) {
        FUN_00405f00(0, (int)DAT_00717420, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    }
    if ((param_1 & 2) != 0) {
        FUN_00405f00(0, (int)DAT_00717424, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        FUN_00405f00(0, (int)DAT_00717428, 0x1f4, 0x199, 2, 0x401b, 1, 9, 0);
    }
    else {
        if ((param_1 & 4) != 0) {
            FUN_00405f00(0, (int)DAT_0071742c, 0, 0, 2, 0x4025, 1, 0xd, 0);
            FUN_00405f00(0, (int)DAT_00717430, 0, 0, 2, 0x4027, 1, 0xf, 0);
        }
        else {
            if ((param_1 & 8) != 0) {
                FUN_00405f00(0, (int)DAT_00717434, 0, 0, 2, 0x400d, 1, 5, 0);
            }
            else {
                if ((param_1 & 0x10) != 0) {
                    FUN_00405f00(0, (int)DAT_00717438, 0, 0, 2, 0x400d, 1, 5, 0);
                    FUN_00405f00(0, (int)DAT_0071743c, 0, 0, 2, 0x401b, 1, 9, 0);
                }
            }
        }
    }
    DAT_006e8eec = _f.local_4;
    DAT_006be744 = _f.local_8;
}
