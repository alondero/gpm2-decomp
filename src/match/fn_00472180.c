// MATCH: exact
// Oracle function at virtual address 0x00472180.

extern char DAT_0040bd00[];
extern char DAT_004725b0[];
extern char DAT_00472a20[];
extern char DAT_00680398;
extern char DAT_00680399;
extern char DAT_0068039a;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069ec20[];
extern char DAT_0069ec24[];
extern char DAT_0069ec28[];
extern unsigned short DAT_006b4754;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern char DAT_00717cd0;
extern char DAT_00717d70[];
extern char DAT_00717d74[];
extern char DAT_00717d78[];
extern char DAT_00717d7c[];
extern int FUN_00403340();
extern int FUN_004417d0();
extern int FUN_0044e0e0();
extern int FUN_0044e240();
extern int FUN_0044ead0();
extern int FUN_004508b0();
extern int FUN_00474f00();
extern int FUN_004e06a0();

void FUN_00472180(void)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0x69;
    _f.local_14 = 0xb9;
    _f.local_10 = 0x110;
    _f.local_c = 0x68;
    _f.local_8 = 0x9a;
    _f.local_4 = 0xcc;
    if (DAT_00717cd0 == 0) {
        DAT_00680398 = *(char *)(DAT_0069ec20 + DAT_006dc7e0 * 0xe78);
        DAT_00680399 = *(char *)(DAT_0069ec24 + DAT_006dc7e0 * 0xe78);
        DAT_0068039a = *(char *)(DAT_0069ec28 + DAT_006dc7e0 * 0xe78);
        DAT_00717cd0 = 1;
    }
    DAT_0069c994 = FUN_004417d0(DAT_006dc7e0, 0) - 1;
    DAT_0069c998 = FUN_004417d0(DAT_006dc7e0, 1) - 1;
    DAT_0069c99c = FUN_004417d0(DAT_006dc7e0, 2) - 1;
    FUN_00474f00(DAT_006dc7e0);
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340("okadvice.edy", DAT_006dc704, 0x2940);
    FUN_0044e0e0((int)DAT_004725b0, (int)DAT_00472a20, (int)DAT_0040bd00);
    FUN_0044e240(0, (int)DAT_00717d70, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (_f.local_1c = 0; _f.local_1c < 3; _f.local_1c++) {
        if ((*(int *)(DAT_0069ec20 + DAT_006dc7e0 * 0xe78 + _f.local_1c * 4) & 1) != 0 && FUN_004417d0(DAT_006dc7e0, _f.local_1c) != 0) {
            _f.local_20 = 2;
        }
        else {
            _f.local_20 = 0;
        }
        FUN_0044e240(0, (int)DAT_00717d74, _f.local_18, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_20 + 0x59, 0x8000);
        if ((*(int *)(DAT_0069ec20 + DAT_006dc7e0 * 0xe78 + _f.local_1c * 4) & 2) != 0 && FUN_004417d0(DAT_006dc7e0, _f.local_1c) != 0) {
            _f.local_24 = 2;
        }
        else {
            _f.local_24 = 0;
        }
        FUN_0044e240(0, (int)DAT_00717d78, _f.local_14, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_24 + 0x59, 0x8000);
        if ((*(int *)(DAT_0069ec20 + DAT_006dc7e0 * 0xe78 + _f.local_1c * 4) & 4) != 0 && FUN_004417d0(DAT_006dc7e0, _f.local_1c) != 0) {
            _f.local_28 = 2;
        }
        else {
            _f.local_28 = 0;
        }
        FUN_0044e240(0, (int)DAT_00717d7c, _f.local_10, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_28 + 0x59, 0x8000);
    }
    FUN_004508b0();
    FUN_0044ead0(0);
    if ((DAT_006b4754 & 8) != 0) {
        FUN_004e06a0(0x24);
    }
}
