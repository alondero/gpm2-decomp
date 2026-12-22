// MATCH: exact
// Oracle function at virtual address 0x00522750.

extern int DAT_00638ba8;
struct block_12 { char bytes[12]; };
extern int FUN_004c3230();
extern int FUN_00522490();
extern int FUN_005226a0();
extern int memcpy();

int FUN_00522750(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        short local_18;
        short local_16;
        short local_14;
        short local_12;
        short local_10;
        char pad_1[1];
        char local_d;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1c = FUN_00522490(param_2);
    if (param_3 == param_2) {
        _f.local_8 = FUN_005226a0(param_2, _f.local_1c);
        memcpy((int)&_f.local_18, _f.local_8, 0xc);
        _f.local_18 = 0;
        _f.local_d = 1;
    }
    else {
        _f.local_4 = FUN_00522490(param_3);
        if (_f.local_1c == -1 || (_f.local_4 < _f.local_1c && *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21) == *(unsigned char *)(param_3 * 0x606 + DAT_00638ba8 + 0x21)) || (_f.local_4 > _f.local_1c && *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21) - 1 == *(unsigned char *)(param_3 * 0x606 + DAT_00638ba8 + 0x21)) || *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21) - 1 > *(unsigned char *)(param_3 * 0x606 + DAT_00638ba8 + 0x21)) {
            _f.local_18 = 0xffff;
        }
        else {
            _f.local_8 = FUN_005226a0(param_2, _f.local_1c);
            _f.local_c = FUN_005226a0(param_3, _f.local_1c);
            if (*(short *)(_f.local_c) == -1 || (*(short *)(_f.local_c) + 0) != *(short *)(_f.local_8)) {
                _f.local_18 = 0xffff;
            }
            else {
                if (FUN_004c3230(*(short *)(_f.local_8 + 2), *(short *)(_f.local_8 + 4), *(short *)(_f.local_8 + 6), *(short *)(_f.local_8 + 8), *(short *)(_f.local_c + 2), *(short *)(_f.local_c + 4), *(short *)(_f.local_c + 6), *(short *)(_f.local_c + 8)) != 0) {
                    _f.local_d = 1;
                    _f.local_16 = *(short *)(_f.local_c + 2) - *(short *)(_f.local_8 + 2);
                    _f.local_14 = *(short *)(_f.local_c + 4) - *(short *)(_f.local_8 + 4);
                    _f.local_12 = *(short *)(_f.local_c + 6) - *(short *)(_f.local_8 + 6);
                    _f.local_10 = *(short *)(_f.local_c + 8) - *(short *)(_f.local_8 + 8);
                }
                else {
                    _f.local_d = 0;
                    _f.local_16 = *(short *)(_f.local_8 + 2) - *(short *)(_f.local_c + 2);
                    _f.local_14 = *(short *)(_f.local_8 + 4) - *(short *)(_f.local_c + 4);
                    _f.local_12 = *(short *)(_f.local_8 + 6) - *(short *)(_f.local_c + 6);
                    _f.local_10 = *(short *)(_f.local_8 + 8) - *(short *)(_f.local_c + 8);
                }
                while (_f.local_10 < 0) {
                    _f.local_10 = _f.local_10 + 0x3e8;
                    if (_f.local_12 != 0) {
                        _f.local_12--;
                    }
                }
                while (_f.local_12 < 0) {
                    _f.local_12 = _f.local_12 + 0x3c;
                    if (_f.local_14 != 0) {
                        _f.local_14--;
                    }
                }
                while (_f.local_14 < 0) {
                    _f.local_14 = _f.local_14 + 0x3c;
                    if (_f.local_16 != 0) {
                        _f.local_16--;
                    }
                }
                _f.local_18 = 0;
            }
        }
    }
    *(struct block_12 *)(param_1) = *(struct block_12 *)&_f.local_18;
    return param_1;
}
