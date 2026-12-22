// MATCH: exact
// Oracle function at virtual address 0x004ed860.

extern int DAT_005b04b0;
extern int DAT_005b08d4;
extern int FUN_004ee590(int, int, int, short);
extern int FUN_004ee5f0(int, int, char, short);

void FUN_004ed860(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        char local_1c;
        char pad_1[3];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        short local_8;
        char pad_2[2];
        unsigned char local_4;
        char pad_3[3];
    } _f;
#pragma pack(pop)

    _f.local_14 = param_1;
    _f.local_c = _f.local_14 + 4;
    _f.local_10 = 0;
    _f.local_18 = 0;
    _f.local_18 = *(short *)(_f.local_14) + DAT_005b08d4;
    _f.local_14 += 2;
    _f.local_8 = *(short *)(_f.local_14);
    while (--_f.local_8 >= 0 && _f.local_10 < 0x280) {
        _f.local_10 = DAT_005b04b0;
        _f.local_4 = *(char *)(_f.local_c);
        _f.local_c++;
        while (_f.local_4 > 0 && _f.local_10 < 0x280) {
            _f.local_10 += *(unsigned char *)(_f.local_c);
            _f.local_c++;
            _f.local_1c = *(char *)(_f.local_c);
            _f.local_c++;
            if (_f.local_1c < 0) {
                _f.local_1c = -_f.local_1c;
                _f.local_20 = _f.local_c;
                _f.local_c++;
                FUN_004ee5f0(_f.local_10, _f.local_18, *(char *)(_f.local_20), _f.local_1c);
                _f.local_10 += _f.local_1c;
                _f.local_4 = _f.local_4 - 1;
            }
            else {
                FUN_004ee590(_f.local_10, _f.local_18, _f.local_c, _f.local_1c);
                _f.local_c += _f.local_1c;
                _f.local_10 += _f.local_1c;
                _f.local_4--;
            }
        }
        _f.local_18++;
    }
}
