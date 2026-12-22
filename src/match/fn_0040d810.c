// MATCH: exact
// Oracle function at virtual address 0x0040d810.

extern char text_colour;
extern int draw_text();
extern int draw_centred_text();
extern int text_width();

void draw_aligned_text(int text, int x, int y, char colour, int width, int flags)
{
#pragma pack(push, 1)
    struct {
        char local_c;
        char pad_1[3];
        int x;
        int old_colour;
    } _f;
#pragma pack(pop)

    _f.old_colour = text_colour;
    _f.x = x;
    if (width == 0) {
        width = 0x280;
    }
    _f.local_c = 4;
    text_colour = colour;
    if ((flags & 2) != 0) {
        draw_text(text, x - text_width(text, 9), y, 9);
        return;
    }
    else {
        if ((flags & 4) != 0) {
            draw_centred_text(text, x, y, 9);
            return;
        }
    }
    draw_text(text, x, y, 9);
    return;
}
