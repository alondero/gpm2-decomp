// MATCH: exact
// Oracle function at virtual address 0x004039a0.

extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern int FUN_00403d60(char, int);
extern int draw_line();
extern int FUN_00408b40(char, int);

int draw_text(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = param_2;
    while (*(unsigned char *)(param_1) != 0) {
        _f.local_4 = param_2;
        _f.local_8 = 0;
        if (*(unsigned char *)(param_1) == 0x7e) {
            param_3 += 0xf;
            param_1++;
            param_2 = _f.local_c;
            if (*(unsigned char *)(param_1) == 0) {
                break;
            }
        }
        else {
            if (*(unsigned char *)(param_1) == 0x5c && *(unsigned char *)(param_1 + 1) == 0x26) {
                _f.local_8 = 1;
                param_1 += 2;
            }
        }
        glyph_x = param_2;
        glyph_y = param_3;
        glyph_index = *(unsigned char *)(param_1) - 0x20;
        switch (param_4) {
        case 9:
        case 0xa:
            FUN_00408b40(text_colour, param_4);
            break;
        case 1:
            FUN_00408b40(text_colour, 0);
            glyph_x++;
            FUN_00408b40(text_colour, 0);
            break;
        case 3:
            glyph_x++;
            glyph_y++;
            FUN_00408b40(0xa, 0);
            glyph_x++;
            glyph_y++;
            FUN_00408b40(text_colour, 0);
            break;
        case 0xb:
            glyph_x--;
            glyph_y--;
            FUN_00408b40(0xa, 0);
            glyph_x += 2;
            FUN_00408b40(0xa, 0);
            glyph_y += 2;
            FUN_00408b40(0xa, 0);
            glyph_x--;
            FUN_00408b40(0xa, 0);
            FUN_00408b40(0xa, 0);
            glyph_y--;
            FUN_00408b40(0xa, 0);
            glyph_y--;
            FUN_00408b40(0xa, 0);
            glyph_y += 2;
            glyph_y--;
            FUN_00408b40(text_colour, 0);
            break;
        case 6:
            FUN_00408b40(text_colour, 5);
            break;
        case 4:
            FUN_00408b40(text_colour, 5);
            glyph_x++;
            FUN_00408b40(text_colour, 5);
            break;
        case 5:
            glyph_x--;
            glyph_y--;
            FUN_00408b40(0xa, 5);
            glyph_x++;
            glyph_y++;
            FUN_00408b40(text_colour, 5);
            break;
        case 7:
            FUN_00408b40(text_colour, 2);
            break;
        case 2:
            FUN_00408b40(text_colour, 1);
            break;
        case 8:
            FUN_00408b40(text_colour, 7);
            break;
        default:
            FUN_00408b40(text_colour, 0);
            break;
        }
        param_2 += FUN_00403d60(*(char *)(param_1), param_4);
        if (_f.local_8 != 0) {
            draw_line(_f.local_4, param_3 + 0xc, param_2, param_3 + 0xc, text_colour);
        }
        param_1++;
    }
    return param_2;
}
