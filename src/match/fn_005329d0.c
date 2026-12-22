// MATCH: exact
// Oracle function at virtual address 0x005329d0.

extern int DAT_0057b2e6;
extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern int DAT_00638ba8;
extern int FUN_00506c40();

void FUN_005329d0(int param_1, int param_2, int param_3, int param_4, int param_5)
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
        char pad_1[8];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0x33;
    _f.local_28 = 0x10;
    _f.local_24 = param_2;
    _f.local_20 = param_3;
    _f.local_1c = param_4;
    _f.local_18 = param_5;
    if (param_1 != 0) {
        _f.local_4 = 0x89;
    }
    switch (param_3) {
    case 0x6a:
        _f.local_1c = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x80);
        _f.local_18 = *(unsigned char *)(*(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x80) + param_2 * 0x606 + DAT_00638ba8 + 0x19a);
        _f.local_14 = *(unsigned char *)(*(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x80) + param_2 * 0x606 + DAT_00638ba8 + 0x82);
        _f.local_10 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 4);
        _f.local_28 = 0x18;
        break;
    case 4:
        _f.local_1c = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x16);
        _f.local_18 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x6e);
        _f.local_14 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x70);
        _f.local_10 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x72);
        _f.local_28 = 0x18;
        break;
    case 0x69:
        _f.local_1c = *(char *)(param_2 * 0x606 + DAT_00638ba8 + 0x7e);
        _f.local_18 = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21);
        _f.local_14 = *(char *)(*(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x511) * 3 + param_2 * 0x606 + DAT_00638ba8 + 0x519);
        _f.local_28 = 0x14;
        break;
    case 0xb:
        _f.local_1c = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x5e);
        _f.local_18 = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x5f);
        _f.local_14 = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x60);
        _f.local_10 = *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x61);
        _f.local_28 = 0x18;
        break;
    case 0x6b:
        _f.local_1c = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0xc);
        _f.local_18 = *(short *)(DAT_00638818 + param_2 * 0xe);
        _f.local_14 = *(short *)(DAT_0063881a + param_2 * 0xe);
        _f.local_10 = *(short *)(DAT_0063881c + param_2 * 0xe);
        _f.local_28 = 0x18;
        break;
    case 0xc:
    case 0xe:
        _f.local_18 = DAT_0057b2e6;
        break;
    }
    if (param_3 >= 0xc8) {
        FUN_00506c40(_f.local_4, 0, 0xfe, 0, (int)&_f.local_24, _f.local_28);
    }
    if (param_3 >= 0x64 && DAT_0057b2e6 == 0) {
        FUN_00506c40(_f.local_4, 0, 0xfd, 0, (int)&_f.local_24, _f.local_28);
    }
    else {
        if (param_3 < 0x64) {
            FUN_00506c40(_f.local_4, 0, 0xfc, 0, (int)&_f.local_24, _f.local_28);
        }
    }
}
