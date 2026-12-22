// MATCH: exact
// Oracle function at virtual address 0x004644d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "part.h"
#include "control.h"
#include "team.h"

extern int page_draw;
extern int page_choice_1;
extern int page_choice_3;
extern char team_names;
extern int DAT_006b7414;
extern int panel_handler;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char panel_text;
extern int app_instance;
extern char part_count;
extern char DAT_00717ae0;
extern unsigned char *component_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00404210(unsigned char param_1);
int refresh_panel(void);
int enable_control(int param_1, int param_2);
int draw_driver_aids_page(void);
int FUN_00464030(void);
int FUN_00464750(void);
int FUN_00464920(void);
int FUN_00464cd0(int param_1, int param_2, int param_3);
int FUN_00476d50(int param_1, int param_2);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();
int strcpy();

void FUN_004644d0(void)
{
    struct {
        int ss;
        int ff;
        int vv;
        int local_d4;
        char local_d0[200];
        int local_8;
    } s;

    LoadStringA(app_instance, 0x12f5, &text_buffer, 0xff);
    s.vv = (int)&text_buffer;
    strcpy(&panel_text, s.vv);
    panel_controls[0].key = 0x6e;
    panel_controls[0].field_30 = FUN_00404210(panel_text);
    enable_control(0, 0);
    enable_control(1, 0);
    panel_handler = FUN_00464030;
    s.local_8 = FUN_00464cd0(page_choice_1, (int)player_team, page_choice_3);
    if (s.local_8 == -1) {
        if (page_draw == draw_driver_aids_page) {
            s.local_d4 = FUN_00476d50(page_choice_1, page_choice_3 - 0x13);
        }
        else {
            s.local_d4 = parts[(unsigned int)(unsigned char)(&part_count)[page_choice_3] + page_choice_3 * 0x10 - 1].cost;
        }
        LoadStringA(app_instance, 0x1f3b, &text_buffer, 0xff);
        s.ff = (int)&text_buffer;
        sprintf(s.local_d0, s.ff,
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            prefixed_money_text(&DAT_00717ae0, s.local_d4));
        text_colour = 0xb;
        draw_text(s.local_d0, 0xaf, 0x140, 0);
        panel_handler = FUN_00464750;
        DAT_006b7414 = s.local_d4;
    }
    else {
        LoadStringA(app_instance, 0x1f3d, &text_buffer, 0xff);
        s.ss = (int)&text_buffer;
        sprintf(s.local_d0, s.ss,
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            (&component_names)[s.local_8]);
        text_colour = 0xb;
        draw_text(s.local_d0, 0xaf, 0x140, 0);
        panel_handler = FUN_00464920;
        DAT_006b7414 = s.local_8;
    }
    refresh_panel();
}
