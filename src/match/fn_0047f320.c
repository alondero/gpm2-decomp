// MATCH: exact
// Oracle function at virtual address 0x0047f320.

#include "team.h"

extern int page_choice_1;
extern int DAT_006b7430;
extern short player_team;
extern char text_colour;
extern char s__d____00718720[];
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_0047f320(int param_1, int redraw)
{
    struct {
        int row;
        int left;
        int value;
        char text[12];
    } f;

    f.left = 0x131;
    f.row = param_1 * 0x14 + 0x9b;
    f.value = (unsigned int)teams[player_team].field_100[(&DAT_006b7430)[page_choice_1 + param_1]][0];
    restore_area(f.left, f.row, 100, 0x10);
    restore_area(f.left + 0x96, f.row, 0x22, 0x10);
    draw_bar(f.left, f.row, 100, 0x10, f.value, 100, 4);
    text_colour = 0xb;
    sprintf(f.text, s__d____00718720, f.value);
    draw_text(f.text, f.left + 0x96, f.row, 0);
    if (redraw != 0) {
        show_area(f.left, f.row, 200, 0x11);
    }
}
