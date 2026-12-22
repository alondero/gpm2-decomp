// MATCH: exact
// Oracle function at virtual address 0x00405530.

extern int glyph_index;
extern int draw_horizontal_line();
extern int draw_vertical_line();
extern int FUN_00405410();
extern int FUN_004054a0();

void draw_line(int left, int top, int right, int bottom, int colour)
{
#pragma pack(push, 1)
    struct {
        int height;
        int local_8;
        int width;
    } _f;
#pragma pack(pop)

    glyph_index = colour;
    if (bottom == top) {
        if (right < left) {
            _f.local_8 = left;
            left = right;
            right = _f.local_8;
        }
        draw_horizontal_line(left, top, right - left);
    }
    else {
        if (right == left) {
            if (bottom < top) {
                _f.local_8 = top;
                top = bottom;
                bottom = _f.local_8;
            }
            draw_vertical_line(left, top, bottom - top);
        }
        else {
            if (bottom < top) {
                _f.local_8 = top;
                top = bottom;
                bottom = _f.local_8;
                _f.local_8 = left;
                left = right;
                right = _f.local_8;
            }
            _f.width = right - left;
            _f.height = bottom - top;
            if (_f.width > 0) {
                if ((_f.height + 0) < _f.width) {
                    FUN_00405410(left, top, _f.width, _f.height, 1);
                }
                else {
                    FUN_004054a0(left, top, _f.width, _f.height, 1);
                }
            }
            else {
                _f.width = -_f.width;
                if ((_f.height + 0) < _f.width) {
                    FUN_00405410(left, top, _f.width, _f.height, -1);
                }
                else {
                    FUN_004054a0(left, top, _f.width, _f.height, -1);
                }
            }
        }
    }
}
