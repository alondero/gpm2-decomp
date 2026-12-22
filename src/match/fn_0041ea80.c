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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_recruitment_panel(void);
int recruitment_panel_action(void);
int FUN_004415c0(unsigned int param_1, unsigned int param_2);
int sprintf();

void show_recruitment_panel(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int index;
        char text[140];
    } s;

    s.index = 0;
    page_choice_1 = 0;
    page_choice_2 = FUN_004415c0((int)staff_kind, (int)player_team);
    LoadStringA(app_instance, 0x193c, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    sprintf(s.text, s.ff);
    open_panel(s.text, 0x140, 0x1a0, 4, draw_recruitment_panel, recruitment_panel_action);
    panel_x = 0x12f;
    panel_y = 0x1e;
    add_panel_buttons(1);
    LoadStringA(app_instance, 0x12f3, &text_buffer, 0xff);
    s.ss = (int)&text_buffer;
    add_panel_control(0, s.ss, 0x40, 0, 3, 0x6e, 1, 0, 0x4000);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    s.cc = (int)&text_buffer;
    add_panel_control(0, s.cc, 0xa9, 0, 2, 0x66, 2, 0, 0x4000);
    for (; s.index < 0x10; s.index = s.index + 1) {
        add_panel_hotspot(s.index, 0x12, s.index * 0x10 + 0x37, panel_width - 0x24, 0x14);
    }
    show_panel(0);
}
