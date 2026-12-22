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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
int draw_winning_points_panel(void);
int winning_points_panel_action(void);
int add_customise_buttons(unsigned char param_1);
int add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void show_winning_points_panel(void)
{
    struct {
        int address;
        int local_18;
        int *local_14;
        char local_10[12];
    } f;

    f.local_14 = scratch_buffer;
    LoadStringA(app_instance, 0x1194, &text_buffer, 0xff);
    f.address = (int)&text_buffer;
    open_panel(f.address, 0x158, 0x184, 0, draw_winning_points_panel, winning_points_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (f.local_18 = 0; f.local_18 < 0x16; f.local_18 = f.local_18 + 1) {
        *f.local_14 = (int)*(short *)(&points_for_place + f.local_18 * 2);
        f.local_14 = f.local_14 + 1;
    }
    for (f.local_18 = 0; f.local_18 < 10; f.local_18 = f.local_18 + 1) {
        sprintf(f.local_10, &DAT_007170b0, (int)*(short *)(&points_for_place + f.local_18 * 2));
        add_panel_text_field(0x46, f.local_18 * 0x12 + 0x36, 0x69, f.local_18 * 0x12 + 0x46, 0, 2, f.local_10, 0);
    }
    for (f.local_18 = 0; f.local_18 < 10; f.local_18 = f.local_18 + 1) {
        sprintf(f.local_10, &DAT_007170b4, (int)*(short *)(&DAT_006b37e4 + f.local_18 * 2));
        add_panel_text_field(0xe6, f.local_18 * 0x12 + 0x36, 0x109, f.local_18 * 0x12 + 0x46, 0, 2, f.local_10, 0);
    }
    sprintf(f.local_10, &DAT_007170b8, (int)DAT_006b37f8);
    add_panel_text_field(0x46, 0x129, 0x6e, 0x139, 0, 2, f.local_10, 0);
    sprintf(f.local_10, &DAT_007170bc, (int)points_for_pole);
    add_panel_text_field(0x46, 0x14c, 0x6e, 0x15c, 0, 2, f.local_10, 0);
    show_panel(0);
}
