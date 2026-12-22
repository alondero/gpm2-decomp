// MATCH: exact
// Oracle function at virtual address 0x0040d810.

extern char text_colour;
extern int draw_text();
extern int draw_centred_text();
extern int text_width();

void draw_aligned_text(int param_1, int param_2, int param_3, char param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = text_colour;
    _f.local_8 = param_2;
    if (param_5 == 0) {
        param_5 = 0x280;
    }
    _f.local_c = 4;
    text_colour = param_4;
    if ((param_6 & 2) != 0) {
        draw_text(param_1, param_2 - text_width(param_1, 9), param_3, 9);
        return;
    }
    else {
        if ((param_6 & 4) != 0) {
            draw_centred_text(param_1, param_2, param_3, 9);
            return;
        }
    }
    draw_text(param_1, param_2, param_3, 9);
    return;
}
