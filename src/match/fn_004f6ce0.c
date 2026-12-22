// MATCH: exact
// Oracle function at virtual address 0x004f6ce0.

extern int DAT_00638ba8;
extern char DAT_006811a0[];
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char DAT_006811a6[];
extern int DAT_0068ec62;
extern int FUN_00405530();
extern int FUN_00407da0();
extern int FUN_004a1b80();

void FUN_004f6ce0(void)
{
#pragma pack(push, 1)
    struct {
        int local_30;
        char local_2c[2];
        short local_2a;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        short local_4;
        short local_2;
    } _f;
#pragma pack(pop)

    _f.local_30 = 0;
    _f.local_10 = *(short *)DAT_006811a0 / 3;
    _f.local_20 = *(short *)DAT_006811a0 * 2 / 3;
    _f.local_c = (int)(DAT_006811a0 + 0xdaca);
    for (_f.local_30 = 0; ((&DAT_0068ec62)[0] + 0) > _f.local_30; _f.local_30++) {
        _f.local_1c = *(short *)(_f.local_c) * 0x10b / 0x280 + 0x18;
        _f.local_28 = *(short *)(_f.local_c + 2) * 0x93 / 0x1cc + 0x23;
        FUN_00407da0(_f.local_1c, _f.local_28, _f.local_1c + 2, _f.local_28 + 2, 0xa0);
        _f.local_c += 0xe;
    }
    _f.local_c = (int)(DAT_006811a0 + 2);
    for (_f.local_30 = 0; (*(short *)DAT_006811a0 + 0) > _f.local_30; _f.local_30++) {
        _f.local_1c = *(short *)(_f.local_c) * 0x10b / 0x280 + 0x18;
        _f.local_28 = *(short *)(_f.local_c + 2) * 0x93 / 0x1cc + 0x23;
        FUN_00407da0(_f.local_1c, _f.local_28, _f.local_1c + 2, _f.local_28 + 2, 0x19);
        _f.local_c += 0xe;
    }
    for (_f.local_30 = 0; _f.local_30 < 3; _f.local_30++) {
        switch (_f.local_30) {
        case 0:
            _f.local_8 = 0;
            break;
        case 1:
            _f.local_8 = _f.local_10;
            break;
        case 2:
            _f.local_8 = _f.local_20;
            break;
        }
        _f.local_4 = *(short *)(DAT_00638ba8);
        _f.local_2 = *(short *)(DAT_00638ba8 + 2);
        _f.local_14 = *(short *)(DAT_00638ba8 + 0xa);
        *(short *)(DAT_00638ba8) = *(short *)(DAT_006811a2 + _f.local_8 * 0xe);
        *(short *)(DAT_00638ba8 + 2) = *(short *)(DAT_006811a4 + _f.local_8 * 0xe);
        *(short *)(DAT_00638ba8 + 0xa) = *(short *)(DAT_006811a6 + _f.local_8 * 0xe);
        *(int *)_f.local_2c = FUN_004a1b80(0, 0xa);
        _f.local_18 = *(short *)_f.local_2c * 0x10b / 0x280 + 0x18;
        _f.local_24 = _f.local_2a * 0x93 / 0x1cc + 0x23;
        *(int *)_f.local_2c = FUN_004a1b80(0, -0xa);
        _f.local_1c = *(short *)_f.local_2c * 0x10b / 0x280 + 0x18;
        _f.local_28 = _f.local_2a * 0x93 / 0x1cc + 0x23;
        FUN_00405530(_f.local_1c, _f.local_28, _f.local_18, _f.local_24, 0x40);
        FUN_00405530(_f.local_1c + 1, _f.local_28, _f.local_18 + 1, _f.local_24, 0xdc);
        FUN_00405530(_f.local_1c + 1, _f.local_28, _f.local_18 + 1, _f.local_24, 0x40);
        FUN_00405530(_f.local_1c + 2, _f.local_28, _f.local_18 + 2, _f.local_24, 0x40);
        *(short *)(DAT_00638ba8) = _f.local_4;
        *(short *)(DAT_00638ba8 + 2) = _f.local_2;
        *(short *)(DAT_00638ba8 + 0xa) = _f.local_14;
    }
}
