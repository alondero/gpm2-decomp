// MATCH: exact
// Oracle function at virtual address 0x0052ba40.

extern int scratch_buffer;
extern int draw_picture();

void FUN_0052ba40(int picture, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int picture;
        int picture_2;
        int y;
        int x;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 6;
    _f.x = param_5;
    _f.y = param_6;
    if ((param_7 & 2) != 0) {
        if ((param_7 & 4) != 0) {
            _f.x -= _f.local_4 * 0xb;
        }
        else {
            _f.x -= _f.local_4 * 9;
        }
    }
    if ((param_7 & 4) != 0) {
        draw_picture(picture, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
        _f.x += 2;
    }
    _f.x += _f.local_4;
    draw_picture(param_2 / 0xa, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += _f.local_4;
    draw_picture(param_2 % 0xa, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += 2;
    _f.x += _f.local_4;
    draw_picture(param_3 / 0xa, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += _f.local_4;
    draw_picture(param_3 % 0xa, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += 4;
    _f.x += _f.local_4;
    _f.picture = param_4 / 0x64;
    draw_picture(_f.picture, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += _f.local_4;
    _f.picture_2 = (param_4 - _f.picture * 0x64) / 0xa;
    draw_picture(_f.picture_2, _f.x, _f.y, 0x10, 0x10, scratch_buffer);
    _f.x += _f.local_4;
    draw_picture(param_4 - ((_f.picture + 0) * 0x64 + _f.picture_2 * 0xa), _f.x, _f.y, 0x10, 0x10, scratch_buffer);
}
