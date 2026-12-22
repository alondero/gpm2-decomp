// MATCH: exact
// Oracle function at virtual address 0x0047f320.

#include "team.h"

extern int DAT_0069c994;
extern int DAT_006b7430;
extern short player_team;
extern char text_colour;
extern char s__d____00718720[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0047f320(int param_1, int param_2)
{
    struct {
        int row;
        int left;
        int value;
        char text[12];
    } f;

    f.left = 0x131;
    f.row = param_1 * 0x14 + 0x9b;
    f.value = (unsigned int)teams[player_team].field_100[(&DAT_006b7430)[DAT_0069c994 + param_1]][0];
    restore_area(f.left, f.row, 100, 0x10);
    restore_area(f.left + 0x96, f.row, 0x22, 0x10);
    FUN_00476150(f.left, f.row, 100, 0x10, f.value, 100, 4);
    text_colour = 0xb;
    sprintf(f.text, s__d____00718720, f.value);
    draw_text(f.text, f.left + 0x96, f.row, 0);
    if (param_2 != 0) {
        show_area(f.left, f.row, 200, 0x11);
    }
}
