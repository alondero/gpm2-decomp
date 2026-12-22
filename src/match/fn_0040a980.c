// MATCH: exact
// Oracle function at virtual address 0x0040a980.

extern unsigned int DAT_006b9554;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715408;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00404210(unsigned char param_1);
int FUN_00404f90(int param_1, int param_2, int param_3, int param_4);
int FUN_00405150(int param_1, unsigned int param_2, int param_3);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_0040ada0(int param_1, int param_2, int param_3, int param_4);
int FUN_0040ae50(int param_1);

void FUN_0040a980(int param_1, int param_2, int param_3, unsigned int param_4, char *param_5)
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
    f.xbase = param_1 + 10;
    f.ybase = param_2 + 8;
    f.length = 0;
    FUN_0040ada0(param_1, param_2, param_3 * 0x10 + param_1 + 0x14, param_2 + 200);
    DAT_006dd4f8 = 10;
    DAT_006b9554 = 0;
    for (f.box = 0; f.box < 0xf; f.box = f.box + 1) {
        *(unsigned int *)(&DAT_00713d50 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d54 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d58 + f.box * 0x14) = 0;
        *(unsigned int *)(&DAT_00713d5c + f.box * 0x14) = 0;
    }
    FUN_00404f90(param_1, param_2, param_3, param_4);
    param_2 = f.ybase;
    f.box = 0;
    while (1) {
        if (*f.cursor == '@') break;
        if (*f.cursor == '~') {
            param_2 = param_2 - 1;
            FUN_00405150(param_1, param_2, param_3);
            param_2 = param_2 + 0xb;
            f.cursor = f.cursor + 2;
        }
        else {
            if (*f.cursor != 0) {
                *(int *)(&DAT_00713d50 + f.box * 0x14) = f.xbase - 10;
                *(int *)(&DAT_00713d54 + f.box * 0x14) = param_2;
                *(int *)(&DAT_00713d58 + f.box * 0x14) = (f.xbase - 10) + param_3 * 0x10;
                *(int *)(&DAT_00713d5c + f.box * 0x14) = param_2 + 0xf;
                f.box = f.box + 1;
                f.length = 0;
                f.xcursor = f.xbase;
                f.current = *f.cursor;
                f.cursor = f.cursor + 1;
                while (f.current != 0) {
                    if (f.current == '&') {
                        f.width = FUN_00404210((unsigned int)(unsigned char)*f.cursor);
                        FUN_00405530(f.xcursor, param_2 + 0xc, f.width + f.xcursor, param_2 + 0xc, 10);
                    }
                    else {
                        f.text[f.length] = f.current;
                        f.length = f.length + 1;
                        f.xcursor = f.xcursor + FUN_00404210((int)f.current) + 1;
                    }
                    f.current = *f.cursor;
                    f.cursor = f.cursor + 1;
                }
                f.text[f.length] = 0;
                FUN_004039a0(f.text, f.xbase, param_2, 7);
                param_2 = param_2 + 0x10;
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
