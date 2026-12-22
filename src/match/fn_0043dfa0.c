// MATCH: exact
// Oracle function at virtual address 0x0043dfa0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char points_for_place;
extern char DAT_006b37e4;
extern short DAT_006b37f8;
extern short points_for_pole;
extern int panel_y;
extern char text_buffer;
extern int panel_x;
extern int app_instance;
extern int scratch_buffer;
extern int panel_flags;
extern char DAT_007170b0;
extern char DAT_007170b4;
extern char DAT_007170b8;
extern char DAT_007170bc;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int draw_winning_points_panel(void);
int winning_points_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_winning_points_panel(void)
{
    int i;
    int *local_1;
    char the_text[12];
    int this_address;

    local_1 = scratch_buffer;
    LoadStringA(app_instance, 0x1194, &text_buffer, 0xff);
    this_address = (int)&text_buffer;
    open_panel(this_address, 0x158, 0x184, 0, draw_winning_points_panel, winning_points_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (i = 0; i < 0x16; i = i + 1) {
        *local_1 = (int)*(short *)(&points_for_place + i * 2);
        local_1 = local_1 + 1;
    }
    for (i = 0; i < 10; i = i + 1) {
        sprintf(the_text, &DAT_007170b0, (int)*(short *)(&points_for_place + i * 2));
        add_panel_text_field(0x46, i * 0x12 + 0x36, 0x69, i * 0x12 + 0x46, 0, 2, the_text, 0);
    }
    for (i = 0; i < 10; i = i + 1) {
        sprintf(the_text, &DAT_007170b4, (int)*(short *)(&DAT_006b37e4 + i * 2));
        add_panel_text_field(0xe6, i * 0x12 + 0x36, 0x109, i * 0x12 + 0x46, 0, 2, the_text, 0);
    }
    sprintf(the_text, &DAT_007170b8, (int)DAT_006b37f8);
    add_panel_text_field(0x46, 0x129, 0x6e, 0x139, 0, 2, the_text, 0);
    sprintf(the_text, &DAT_007170bc, (int)points_for_pole);
    add_panel_text_field(0x46, 0x14c, 0x6e, 0x15c, 0, 2, the_text, 0);
    show_panel(0);
}
