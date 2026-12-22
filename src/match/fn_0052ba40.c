// MATCH: exact
// Oracle function at virtual address 0x0052ba40.

extern int scratch_buffer;
extern int draw_picture();

void FUN_0052ba40(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 6;
    _f.local_8 = param_5;
    _f.local_c = param_6;
    if ((param_7 & 2) != 0) {
        if ((param_7 & 4) != 0) {
            _f.local_8 -= _f.local_4 * 0xb;
        }
        else {
            _f.local_8 -= _f.local_4 * 9;
        }
    }
    if ((param_7 & 4) != 0) {
        draw_picture(param_1, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
        _f.local_8 += 2;
    }
    _f.local_8 += _f.local_4;
    draw_picture(param_2 / 0xa, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += _f.local_4;
    draw_picture(param_2 % 0xa, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += 2;
    _f.local_8 += _f.local_4;
    draw_picture(param_3 / 0xa, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += _f.local_4;
    draw_picture(param_3 % 0xa, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += 4;
    _f.local_8 += _f.local_4;
    _f.local_14 = param_4 / 0x64;
    draw_picture(_f.local_14, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += _f.local_4;
    _f.local_10 = (param_4 - _f.local_14 * 0x64) / 0xa;
    draw_picture(_f.local_10, _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
    _f.local_8 += _f.local_4;
    draw_picture(param_4 - ((_f.local_14 + 0) * 0x64 + _f.local_10 * 0xa), _f.local_8, _f.local_c, 0x10, 0x10, scratch_buffer);
}
