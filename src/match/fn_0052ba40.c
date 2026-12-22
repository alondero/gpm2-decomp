// MATCH: exact
// Oracle function at virtual address 0x0052ba40.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int scratch_buffer;
extern int draw_picture();

void draw_time_digits(int picture, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int y;
    int i;
    int local_1;
    int picture_3;
    int picture_2;

    local_1 = 6;
    i = param_5;
    y = param_6;
    if ((param_7 & 2) != 0) {
        if ((param_7 & 4) != 0) {
            i -= local_1 * 0xb;
        }
        else {
            i -= local_1 * 9;
        }
    }
    if ((param_7 & 4) != 0) {
        draw_picture(picture, i, y, 0x10, 0x10, scratch_buffer);
        i += 2;
    }
    i += local_1;
    draw_picture(param_2 / 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += local_1;
    draw_picture(param_2 % 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += 2;
    i += local_1;
    draw_picture(param_3 / 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += local_1;
    draw_picture(param_3 % 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += 4;
    i += local_1;
    picture_3 = param_4 / 0x64;
    draw_picture(picture_3, i, y, 0x10, 0x10, scratch_buffer);
    i += local_1;
    picture_2 = (param_4 - picture_3 * 0x64) / 0xa;
    draw_picture(picture_2, i, y, 0x10, 0x10, scratch_buffer);
    i += local_1;
    draw_picture(param_4 - (picture_3 * 0x64 + picture_2 * 0xa), i, y, 0x10, 0x10, scratch_buffer);
}
