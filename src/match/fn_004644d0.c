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
extern int asking_price;
extern int panel_handler;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char panel_text;
extern int app_instance;
extern char part_count;
extern char DAT_00717ae0;
extern unsigned char *component_names;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int refresh_panel(void);
int enable_control(int control, int redraw);
int draw_driver_aids_page(void);
int buy_technology_panel_action(void);
int buy_designs_panel_action(void);
int swap_technology_panel_action(void);
int part_worth_swapping(int team, int other_team, int component_to_skip);
int technology_cost(int team, int line);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();
int strcpy();

void ask_for_technology(void)
{
    int local_8;
    int the_text;
    int local_1;
    char text_2[200];
    int format_b;
    int format_2;

    LoadStringA(app_instance, 0x12f5, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    strcpy(&panel_text, the_text);
    panel_controls[0].key = 0x6e;
    panel_controls[0].underline_width = label_letter_width(panel_text);
    enable_control(0, 0);
    enable_control(1, 0);
    panel_handler = buy_technology_panel_action;
    local_8 = part_worth_swapping(page_choice_1, (int)player_team, page_choice_3);
    if (local_8 == -1) {
        if (page_draw == draw_driver_aids_page) {
            local_1 = technology_cost(page_choice_1, page_choice_3 - 0x13);
        }
        else {
            local_1 = parts[(unsigned int)(unsigned char)(&part_count)[page_choice_3] + page_choice_3 * 0x10 - 1].cost;
        }
        LoadStringA(app_instance, 0x1f3b, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        sprintf(text_2, format_2,
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            prefixed_money_text(&DAT_00717ae0, local_1));
        text_colour = 0xb;
        draw_text(text_2, 0xaf, 0x140, 0);
        panel_handler = buy_designs_panel_action;
        asking_price = local_1;
    }
    else {
        LoadStringA(app_instance, 0x1f3d, &text_buffer, 0xff);
        format_b = (int)&text_buffer;
        sprintf(text_2, format_b,
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            (&component_names)[local_8]);
        text_colour = 0xb;
        draw_text(text_2, 0xaf, 0x140, 0);
        panel_handler = swap_technology_panel_action;
        asking_price = local_8;
    }
    refresh_panel();
}
