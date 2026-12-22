// MATCH: exact
// Oracle function at virtual address 0x00462050.

extern int page_choice_1;
extern char DAT_0069eb6d[];
extern char DAT_0069ebcc[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717aa0[];
extern int draw_text();
extern int draw_centred_text();
extern int show_area();
extern int draw_bar();
extern int restore_area();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00462050(int param_1, int redraw)
{
    int the_text;
    int y;
    int i;
    int the_value;
    char text_2[12];

    i = 0x91;
    y = param_1 * 0x14 + 0x90;
    if (param_1 == 5 && page_choice_1 != 0) {
        param_1++;
    }
    else {
        if (param_1 == 6 && page_choice_1 != 0) {
            y = (param_1 - 1) * 0x14 + 0x90;
        }
    }
    the_value = ((unsigned char (*)[3704])(DAT_0069ebcc + param_1 + page_choice_1))[player_team][0];
    restore_area(i, y, 0x64, 0x10);
    restore_area(i + 0x96, y, 0x28, 0x10);
    draw_bar(i, y, 0x64, 0xf, the_value, 0x64, 4);
    text_colour = 0xb;
    sprintf((int)text_2, (int)DAT_00717aa0, the_value);
    draw_text((int)text_2, i + 0x96, y, 0);
    if (((unsigned char (*)[3704])(DAT_0069eb6d + param_1 + page_choice_1))[player_team][0] >= 0xa) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x23a5, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        draw_centred_text(the_text, i + 0x32, y + 1, 0);
    }
    if (redraw != 0) {
        show_area(i, y, 0xc8, 0x11);
    }
}
