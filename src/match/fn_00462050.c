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
#pragma pack(push, 1)
    struct {
        int text;
        int y;
        int x;
        int value;
        char text_2[12];
    } _f;
#pragma pack(pop)

    _f.x = 0x91;
    _f.y = param_1 * 0x14 + 0x90;
    if (param_1 == 5 && page_choice_1 != 0) {
        param_1++;
    }
    else {
        if (param_1 == 6 && page_choice_1 != 0) {
            _f.y = (param_1 - 1) * 0x14 + 0x90;
        }
    }
    _f.value = ((unsigned char (*)[3704])(DAT_0069ebcc + param_1 + page_choice_1))[player_team][0];
    restore_area(_f.x, _f.y, 0x64, 0x10);
    restore_area(_f.x + 0x96, _f.y, 0x28, 0x10);
    draw_bar(_f.x, _f.y, 0x64, 0xf, _f.value, 0x64, 4);
    text_colour = 0xb;
    sprintf((int)_f.text_2, (int)DAT_00717aa0, _f.value);
    draw_text((int)_f.text_2, _f.x + 0x96, _f.y, 0);
    if (((unsigned char (*)[3704])(DAT_0069eb6d + param_1 + page_choice_1))[player_team][0] >= 0xa) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x23a5, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_centred_text(_f.text, _f.x + 0x32, _f.y + 1, 0);
    }
    if (redraw != 0) {
        show_area(_f.x, _f.y, 0xc8, 0x11);
    }
}
