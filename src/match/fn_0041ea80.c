// MATCH: exact
// Oracle function at virtual address 0x0041ea80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int page_choice_1;
extern int page_choice_2;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_recruitment_panel(void);
int recruitment_panel_action(void);
int FUN_004415c0(unsigned int param_1, unsigned int team);
int sprintf();

void show_recruitment_panel(void)
{
    struct {
        int label;
        int label_2;
        int format;
        int index;
        char text[140];
    } s;

    s.index = 0;
    page_choice_1 = 0;
    page_choice_2 = FUN_004415c0((int)staff_kind, (int)player_team);
    LoadStringA(app_instance, 0x193c, &text_buffer, 0xff);
    s.format = (int)&text_buffer;
    sprintf(s.text, s.format);
    open_panel(s.text, 0x140, 0x1a0, 4, draw_recruitment_panel, recruitment_panel_action);
    panel_x = 0x12f;
    panel_y = 0x1e;
    add_panel_buttons(1);
    LoadStringA(app_instance, 0x12f3, &text_buffer, 0xff);
    s.label_2 = (int)&text_buffer;
    add_panel_control(0, s.label_2, 0x40, 0, 3, 0x6e, 1, 0, 0x4000);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    s.label = (int)&text_buffer;
    add_panel_control(0, s.label, 0xa9, 0, 2, 0x66, 2, 0, 0x4000);
    for (; s.index < 0x10; s.index = s.index + 1) {
        add_panel_hotspot(s.index, 0x12, s.index * 0x10 + 0x37, panel_width - 0x24, 0x14);
    }
    show_panel(0);
}
