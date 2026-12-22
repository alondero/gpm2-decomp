// MATCH: exact
// Oracle function at virtual address 0x004534a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern int panel_y;
extern unsigned char text_buffer;
extern int page_subject;
extern int panel_x;
extern int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int show_panel(unsigned char param_1);
int draw_engine_terms_panel(void);
int engine_terms_panel_action(void);

void show_engine_terms_panel(void)
{
    int local_8[2];

    local_8[1] = 0;
    DAT_0068040c = page_subject;
    LoadStringA(app_instance, 0x242c, &text_buffer, 0xff);
    local_8[0] = (int)&text_buffer;
    open_panel(local_8[0], 0x140, 0xdc, 0, draw_engine_terms_panel, engine_terms_panel_action);
    panel_x = 0x10e;
    panel_y = 0xd8;
    add_panel_buttons(0x10);
    show_panel(0);
}
