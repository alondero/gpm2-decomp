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
        int pixels;
        char count_2;
        char pad_1[3];
        int count;
        int local_14;
        int x;
        int pixels_2;
        short local_8;
        char pad_2[2];
        unsigned char local_4;
        char pad_3[3];
    } _f;
#pragma pack(pop)

    _f.local_14 = param_1;
    _f.pixels_2 = _f.local_14 + 4;
    _f.x = 0;
    _f.count = 0;
    _f.count = *(short *)(_f.local_14) + DAT_005b08d4;
    _f.local_14 += 2;
    _f.local_8 = *(short *)(_f.local_14);
    while (--_f.local_8 >= 0 && _f.x < 0x280) {
        _f.x = DAT_005b04b0;
        _f.local_4 = *(char *)(_f.pixels_2);
        _f.pixels_2++;
        while (_f.local_4 > 0 && _f.x < 0x280) {
            _f.x += *(unsigned char *)(_f.pixels_2);
            _f.pixels_2++;
            _f.count_2 = *(char *)(_f.pixels_2);
            _f.pixels_2++;
            if (_f.count_2 < 0) {
                _f.count_2 = -_f.count_2;
                _f.pixels = _f.pixels_2;
                _f.pixels_2++;
                FUN_004ee5f0(_f.x, _f.count, *(char *)(_f.pixels), _f.count_2);
                _f.x += _f.count_2;
                _f.local_4 = _f.local_4 - 1;
            }
            else {
                FUN_004ee590(_f.x, _f.count, _f.pixels_2, _f.count_2);
                _f.pixels_2 += _f.count_2;
                _f.x += _f.count_2;
                _f.local_4--;
            }
        }
        _f.count++;
    }
}
