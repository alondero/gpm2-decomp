// MATCH: exact
// Oracle function at virtual address 0x004039a0.

extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern int letter_width(char, int);
extern int draw_line();
extern int draw_glyph(char, int);

int draw_text(int text, int x, int y, int font)
{
#pragma pack(push, 1)
    struct {
        int x;
        int local_8;
        int left;
    } _f;
#pragma pack(pop)

    _f.x = x;
    while (*(unsigned char *)(text) != 0) {
        _f.left = x;
        _f.local_8 = 0;
        if (*(unsigned char *)(text) == 0x7e) {
            y += 0xf;
            text++;
            x = _f.x;
            if (*(unsigned char *)(text) == 0) {
                break;
            }
        }
        else {
            if (*(unsigned char *)(text) == 0x5c && *(unsigned char *)(text + 1) == 0x26) {
                _f.local_8 = 1;
                text += 2;
            }
        }
        glyph_x = x;
        glyph_y = y;
        glyph_index = *(unsigned char *)(text) - 0x20;
        switch (font) {
        case 9:
        case 0xa:
            draw_glyph(text_colour, font);
            break;
        case 1:
            draw_glyph(text_colour, 0);
            glyph_x++;
            draw_glyph(text_colour, 0);
            break;
        case 3:
            glyph_x++;
            glyph_y++;
            draw_glyph(0xa, 0);
            glyph_x++;
            glyph_y++;
            draw_glyph(text_colour, 0);
            break;
        case 0xb:
            glyph_x--;
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_x += 2;
            draw_glyph(0xa, 0);
            glyph_y += 2;
            draw_glyph(0xa, 0);
            glyph_x--;
            draw_glyph(0xa, 0);
            draw_glyph(0xa, 0);
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_y += 2;
            glyph_y--;
            draw_glyph(text_colour, 0);
            break;
        case 6:
            draw_glyph(text_colour, 5);
            break;
        case 4:
            draw_glyph(text_colour, 5);
            glyph_x++;
            draw_glyph(text_colour, 5);
            break;
        case 5:
            glyph_x--;
            glyph_y--;
            draw_glyph(0xa, 5);
            glyph_x++;
            glyph_y++;
            draw_glyph(text_colour, 5);
            break;
        case 7:
            draw_glyph(text_colour, 2);
            break;
        case 2:
            draw_glyph(text_colour, 1);
            break;
        case 8:
            draw_glyph(text_colour, 7);
            break;
        default:
            draw_glyph(text_colour, 0);
            break;
        }
        x += letter_width(*(char *)(text), font);
        if (_f.local_8 != 0) {
            draw_line(_f.left, y + 0xc, x, y + 0xc, text_colour);
        }
        text++;
    }
    return x;
}
