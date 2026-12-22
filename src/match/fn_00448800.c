// MATCH: exact
// Oracle function at virtual address 0x00448800.

extern unsigned char DAT_0069c900;
extern char text_colour;
extern char team_bar_shown;
extern char DAT_0071625a;
extern char s__d____d_00717360[];
int draw_text(unsigned char *text, int x, int y, int font);
int FUN_004488f0(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_00448800(int param_1, int redraw)
{
    char this_text[20];
    int saved_a;
    int the_xpos;
    int the_value;

    the_value = (int)DAT_0071625a;
    saved_a = (int)text_colour;
    the_xpos = 0xfa;
    if (((unsigned char)team_bar_shown == 1) && (the_value != 0)) {
        if (param_1 != 0) {
            restore_area(the_xpos, 4, 0x28, 0x14);
        }
        else {
            FUN_004488f0();
        }
        sprintf(this_text, s__d____d_00717360, (unsigned int)DAT_0069c900, the_value);
        text_colour = 10;
        draw_text(this_text, the_xpos, 4, 7);
        if (redraw != 0) {
            show_area(the_xpos, 4, 0x28, 0x14);
        }
        text_colour = (char)saved_a;
    }
}
