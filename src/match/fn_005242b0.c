// MATCH: exact
// Oracle function at virtual address 0x005242b0.

extern char DAT_00678a00[];
extern int DAT_0067d820;
extern short DAT_006811a0;
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char DAT_006811a6[];
extern char DAT_006811a8[];
extern char DAT_006811aa[];
extern char DAT_006811ac[];
extern int DAT_0068ec66;
extern int DAT_006e932c;
extern int FUN_0044d760();
extern int FUN_005244d0();

void FUN_005242b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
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

    _f.local_4 = (int)(DAT_00678a00 + 4);
    _f.local_18 = 0x55f0;
    _f.local_14 = 0x4a38;
    _f.local_10 = 0x3e80;
    _f.local_c = 0x32c8;
    _f.local_8 = 0x2710;
    _f.local_28 = 0;
    _f.local_20 = 1;
    _f.local_1c = _f.local_18;
    _f.local_2c = 0;
    if (FUN_0044d760(DAT_006e932c, "Are you sure. This clear out all information in the data file?", "Track Edit", 1) == 2) {
    }
    else {
        for (; ; _f.local_28++) {
            if (*(short *)(_f.local_4) == 0) {
                DAT_006811a0 = _f.local_28;
                return;
            }
            *(short *)(DAT_006811a2 + _f.local_28 * 0xe) = *(short *)(_f.local_4);
            _f.local_4 += 2;
            *(short *)(DAT_006811a4 + _f.local_28 * 0xe) = *(short *)(_f.local_4);
            _f.local_4 += 2;
            *(short *)(DAT_006811a8 + _f.local_28 * 0xe) = 0;
            _f.local_24 = *(unsigned char *)(*(short *)(DAT_006811a4 + _f.local_28 * 0xe) * 0x280 + *(short *)(DAT_006811a2 + _f.local_28 * 0xe) + DAT_0067d820);
            if (_f.local_24 >= 0x61 && _f.local_24 <= 0x68) {
                _f.local_2c = _f.local_24 - 0x61;
            }
            else {
                if (_f.local_24 >= 0x69 && _f.local_24 <= 0x6d) {
                    _f.local_1c = *(int *)((char *)(((char *)&_f - 0x190)) + _f.local_24 * 4);
                }
                else {
                    if (_f.local_24 == 0x70) {
                        DAT_0068ec66 = _f.local_28;
                        FUN_005244d0();
                    }
                    else {
                        if (_f.local_24 >= 0x71 && _f.local_24 <= 0x73) {
                            *(short *)(DAT_006811a8 + _f.local_28 * 0xe) = _f.local_24;
                        }
                        else {
                            if (_f.local_24 == 0x75) {
                                _f.local_20 = 1 - _f.local_20;
                            }
                        }
                    }
                }
            }
            *(short *)(DAT_006811ac + _f.local_28 * 0xe) = _f.local_20;
            *(short *)(DAT_006811aa + _f.local_28 * 0xe) = _f.local_1c;
            *(short *)(DAT_006811a6 + _f.local_28 * 0xe) = _f.local_2c;
        }
    }
}
