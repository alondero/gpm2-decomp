// MATCH: exact
// Oracle function at virtual address 0x004ed780.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int DAT_005b0a84;
extern int FUN_004ee590(int, int, int, short);
extern int FUN_004ee5f0(int, int, char, short);

void FUN_004ed780(int param_1)
{
#pragma pack(push, 1)
    struct {
        int pixels;
        char count;
        char pad_1[3];
        int local_14;
        int y;
        int x;
        int pixels_2;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_14 = DAT_005b0a84;
    _f.pixels_2 = param_1;
    _f.y = DAT_005b08d4;
    _f.local_4 = DAT_005b08d0 + DAT_005b04b0;
    while (--_f.local_14 >= 0) {
        _f.x = DAT_005b04b0;
        _f.pixels_2++;
        _f.count = 0;
        while (((_f.x += _f.count) + 0) < _f.local_4) {
            _f.count = *(char *)(_f.pixels_2);
            _f.pixels_2++;
            if (_f.count >= 0) {
                _f.pixels = _f.pixels_2;
                _f.pixels_2++;
                FUN_004ee5f0(_f.x, _f.y, *(char *)(_f.pixels), _f.count);
            }
            else {
                _f.count = -_f.count;
                FUN_004ee590(_f.x, _f.y, _f.pixels_2, _f.count);
                _f.pixels_2 += _f.count;
            }
        }
        _f.y++;
    }
    return;
}
