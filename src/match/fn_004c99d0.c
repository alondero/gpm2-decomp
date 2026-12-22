// MATCH: exact
// Oracle function at virtual address 0x004c99d0.

extern char DAT_0069d25e[];
extern char DAT_006ac4fc[];
extern char DAT_006ad16c[];
extern char DAT_006b3d4c[];
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004c9d00();
extern int rand();

void FUN_004c99d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        unsigned char local_4c;
        char pad_1[3];
        int local_48;
        int local_44;
        int local_40;
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
        char local_38;
        char local_37;
        char local_36;
        char local_35;
        char local_34;
        char pad_2[3];
        int local_30;
        char local_2c[16];
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_48 = (int)_f.local_2c;
    _f.local_3c = 3;
    _f.local_3b = 4;
    _f.local_3a = 0xff;
    _f.local_39 = 0xff;
    _f.local_38 = 0xff;
    _f.local_37 = 0xff;
    _f.local_36 = 0xff;
    _f.local_35 = 0xff;
    _f.local_34 = 0xff;
    _f.local_10 = FUN_004c9d00(_f.local_48);
    for (_f.local_54 = 0; _f.local_54 <= _f.local_10; _f.local_54++) {
        _f.local_4c = *(char *)(_f.local_48);
        _f.local_48++;
        if (_f.local_54 < 3) {
            _f.local_4 = 0x1e;
            _f.local_18 = 4;
            _f.local_44 = 0x14;
        }
        else {
            if (_f.local_54 < 6) {
                _f.local_4 = 0xa;
                _f.local_18 = 3;
                _f.local_44 = 0x14;
            }
            else {
                if (_f.local_54 < 0xb) {
                    _f.local_4 = 5;
                    _f.local_18 = 1;
                    _f.local_44 = 5;
                }
                else {
                    _f.local_4 = 5;
                    _f.local_18 = 2;
                    _f.local_44 = 2;
                }
            }
        }
        _f.local_8 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.local_30 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.local_14 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_4 - rand() * 2 / 0x7fff;
        _f.local_58 = rand() * _f.local_44 / 0x7fff + rand() * 2 / 0x7fff + _f.local_18 - rand() * 2 / 0x7fff;
        for (_f.local_40 = 4; _f.local_40 >= 0; _f.local_40--) {
            _f.local_1c = _f.local_8 < 0xa ? _f.local_8 : 0xa;
            _f.local_4 = _f.local_30 < 0xa ? _f.local_30 : 0xa;
            _f.local_c = _f.local_14 < 0xa ? _f.local_14 : 0xa;
            _f.local_50 = _f.local_58 < 0xa ? _f.local_58 : 0xa;
            _f.local_5c = FUN_00441650(_f.local_4c);
            *(short *)(DAT_006b3d4c + _f.local_5c * 0x4c + _f.local_40 * 2) = _f.local_1c;
            _f.local_60 = FUN_004416b0(_f.local_4c);
            *(short *)(DAT_006ac4fc + _f.local_60 * 0x4c + (_f.local_40 + 0) * 2) = _f.local_4;
            _f.local_64 = FUN_00441710(_f.local_4c);
            *(short *)(DAT_006ad16c + _f.local_64 * 0x4c + (_f.local_40 + 0) * 2) = _f.local_c;
            _f.local_68 = FUN_00441770(_f.local_4c);
            *(short *)(DAT_0069d25e + _f.local_68 * 0x4e + _f.local_40 * 2) = _f.local_50;
            _f.local_8 -= _f.local_1c;
            _f.local_30 -= _f.local_4;
            _f.local_14 -= _f.local_c;
            _f.local_58 -= _f.local_50;
        }
    }
}
