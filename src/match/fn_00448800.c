// MATCH: exact
// Oracle function at virtual address 0x00448800.

extern unsigned char DAT_0069c900;
extern char text_colour;
extern char team_bar_shown;
extern char DAT_0071625a;
extern char s__d____d_00717360[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004488f0(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00448800(int param_1, int param_2)
{
    struct frame {
        int value;
        int xpos;
        char text [20];
        int saved;
    } f;

    f.value = (int)DAT_0071625a;
    f.saved = (int)text_colour;
    f.xpos = 0xfa;
    if (((unsigned char)team_bar_shown == 1) && (f.value != 0)) {
        if (param_1 != 0) {
            restore_area(f.xpos, 4, 0x28, 0x14);
        }
        else {
            FUN_004488f0();
        }
        sprintf(f.text, s__d____d_00717360, (unsigned int)DAT_0069c900, f.value);
        text_colour = 10;
        draw_text(f.text, f.xpos, 4, 7);
        if (param_2 != 0) {
            show_area(f.xpos, 4, 0x28, 0x14);
        }
        text_colour = (char)f.saved;
    }
}
