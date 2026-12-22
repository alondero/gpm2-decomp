// MATCH: exact
// Oracle function at virtual address 0x00408b40.

extern int glyph_index;
extern int framebuffer;
extern int regular_font;
int FUN_00408c30(char colour, char font, int param_3, int param_4);

void draw_glyph(char colour, char font)
{
    int saved_mode;
    int table;

    saved_mode = framebuffer;
    table = (int)&regular_font;
    if ((glyph_index < 0) || (glyph_index == 0x83)) {
        goto function_done;
    }
    {
        if (font == 4) {
            FUN_00408c30(colour, font, 0x10, 0x18);
        }
        else if (font == 6) {
            FUN_00408c30(colour, font, 0x14, 0x10);
        }
        else if (font == 9) {
            FUN_00408c30(colour, font, 0x1a, 0x1a);
        }
        else if (font == '\n') {
            FUN_00408c30(colour, font, 0x1a, 0x1a);
        }
        else {
            FUN_00408c30(colour, font, 0x10, 0x10);
        }
    }
    return;
function_done:
    ;
}
