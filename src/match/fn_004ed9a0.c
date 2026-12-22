// MATCH: exact
// Oracle function at virtual address 0x004ed9a0.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int FUN_004ee560();
extern int FUN_004ee590();
extern int FUN_004ee650(int, int, short, int);

void FUN_004ed9a0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int pixels;
        int count;
        int y;
        short local_14;
        char pad_1[2];
        int x;
        int pixels_2;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = DAT_005b08d0 + DAT_005b04b0 - 1;
    _f.pixels_2 = param_1;
    _f.local_14 = *(short *)(_f.pixels_2);
    _f.pixels_2 += 2;
    _f.y = DAT_005b08d4;
    goto LAB_004ed9e6;
LAB_004ed9d9:
    ;
    _f.y -= (short)_f.local_4;
LAB_004ed9e6:
    ;
    *(short *)&_f.local_4 = *(short *)(_f.pixels_2);
    _f.pixels_2 += 2;
    if ((short)_f.local_4 >= 0) {
    }
    else {
        if (((unsigned short)_f.local_4 & 0x4000) != 0) {
            goto LAB_004ed9d9;
        }
        FUN_004ee560((short)_f.local_4, _f.local_8, _f.y);
        *(short *)&_f.local_4 = *(short *)(_f.pixels_2);
        _f.pixels_2 += 2;
        if ((short)_f.local_4 == 0) {
            _f.y++;
            _f.local_14--;
            if (_f.local_14 > 0) {
                goto LAB_004ed9e6;
            }
            goto LAB_004edb50;
        }
    }
    _f.x = DAT_005b04b0;
LAB_004eda6f:
    ;
    _f.x += *(unsigned char *)(_f.pixels_2);
    _f.pixels_2++;
    _f.count = *(char *)(_f.pixels_2);
    _f.pixels_2++;
    if ((_f.count += _f.count) >= 0) {
        FUN_004ee590(_f.x, _f.y, _f.pixels_2, _f.count);
        _f.x += _f.count;
        _f.pixels_2 += _f.count;
        (*(short *)&_f.local_4)--;
        if ((short)_f.local_4 != 0) {
            goto LAB_004eda6f;
        }
        _f.y++;
        _f.local_14--;
        if (_f.local_14 > 0) {
            goto LAB_004ed9e6;
        }
    }
    else {
        _f.count = -_f.count;
        _f.pixels = _f.pixels_2;
        _f.pixels_2 += 2;
        FUN_004ee650(_f.x, _f.y, *(short *)(_f.pixels), _f.count >> 1);
        _f.x += _f.count;
        (*(short *)&_f.local_4)--;
        if ((short)_f.local_4 != 0) {
            goto LAB_004eda6f;
        }
        _f.y++;
        _f.local_14--;
        if (_f.local_14 > 0) {
            goto LAB_004ed9e6;
        }
    }
LAB_004edb50:
    ;
    return;
}
