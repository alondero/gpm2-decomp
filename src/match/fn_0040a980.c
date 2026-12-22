// MATCH: exact
// Oracle function at virtual address 0x0040a980.

extern unsigned int DAT_006b9554;
extern unsigned char text_colour;
extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715408;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int FUN_00404f90(int x, int y, int param_3, int param_4);
int FUN_00405150(int x, unsigned int y, int param_3);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int FUN_0040ada0(int x, int y, int param_3, int param_4);
int FUN_0040ae50(int param_1);

void FUN_0040a980(int x, int y, int param_3, unsigned int param_4, char *param_5)
{
    struct frame {
        char current;
        int xbase;
        int xcursor;
        char text[52];
        int box;
        char *cursor;
        int ybase;
        int width;
        int length;
    } f;

    f.cursor = param_5;
    f.xbase = x + 10;
    f.ybase = y + 8;
    f.length = 0;
    FUN_0040ada0(x, y, param_3 * 0x10 + x + 0x14, y + 200);
    text_colour = 10;
    DAT_006b9554 = 0;
    for (f.box = 0; f.box < 0xf; f.box = f.box + 1) {
        *(unsigned int *)(&DAT_00713d50 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d54 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d58 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d5c + f.box * 0x14) = 0;
    }
    FUN_00404f90(x, y, param_3, param_4);
    y = f.ybase;
    f.box = 0;
    while (1) {
        if (*f.cursor == '@') break;
        if (*f.cursor == '~') {
            y = y - 1;
            FUN_00405150(x, y, param_3);
            y = y + 0xb;
            f.cursor = f.cursor + 2;
        }
        else {
            if (*f.cursor != 0) {
                *(int *)(&DAT_00713d50 + f.box * 0x14) = f.xbase - 10;
                *(int *)(&DAT_00713d54 + f.box * 0x14) = y;
                *(int *)(&DAT_00713d58 + f.box * 0x14) = (f.xbase - 10) + param_3 * 0x10;
                *(int *)(&DAT_00713d5c + f.box * 0x14) = y + 0xf;
                f.box = f.box + 1;
                f.length = 0;
                f.xcursor = f.xbase;
                f.current = *f.cursor;
                f.cursor = f.cursor + 1;
                while (f.current != 0) {
                    if (f.current == '&') {
                        f.width = label_letter_width((unsigned int)(unsigned char)*f.cursor);
                        draw_line(f.xcursor, y + 0xc, f.width + f.xcursor, y + 0xc, 10);
                    }
                    else {
                        f.text[f.length] = f.current;
                        f.length = f.length + 1;
                        f.xcursor = f.xcursor + label_letter_width((int)f.current) + 1;
                    }
                    f.current = *f.cursor;
                    f.cursor = f.cursor + 1;
                }
                f.text[f.length] = 0;
                draw_text(f.text, f.xbase, y, 7);
                y = y + 0x10;
            }
            else {
                f.cursor = f.cursor + 1;
            }
        }
    }
outer_done:
    DAT_006b9554 = f.box - 1;
    FUN_0040ae50(DAT_00715408);
}
