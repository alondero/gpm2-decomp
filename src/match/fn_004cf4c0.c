// MATCH: exact
// Oracle function at virtual address 0x004cf4c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "event.h"
#include "team.h"

extern unsigned char event_index;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
extern unsigned char *manager_names;
extern char s_td_pman2_pcx_007199c0[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int sprintf();

void draw_contract_expired_panel(void)
{
    char *first_row_9;
    int i;
    char *this_else_format;
    char *third_row_n;
    char the_text[272];
    char *second_row_2;
    int j;
    char *else_text_2;
    char *if_format_6;
    char *if_text_2;

    i = 0x140;
    j = 0x5f;
    load_backdrop(s_td_pman2_pcx_007199c0, 0x34);
    text_colour = 0xb;
    draw_text((&manager_names)[teams[player_team].manager], i,
        j, 0);
    j = j + 0x14;
    if (events[(unsigned int)event_index].kind == 0x11) {
        LoadStringA(app_instance, events[(unsigned int)event_index].values[1] + 0x131,
            &title_buffer, 0xff);
        if_text_2 = (char *)&title_buffer;
        LoadStringA(app_instance, 0x1b6d, &text_buffer, 0xff);
        if_format_6 = (char *)&text_buffer;
        sprintf(the_text, if_format_6, if_text_2);
    }
    else {
        LoadStringA(app_instance, events[(unsigned int)event_index].kind + 0x11f, &title_buffer,
            0xff);
        else_text_2 = (char *)&title_buffer;
        LoadStringA(app_instance, 0x1b6d, &text_buffer, 0xff);
        this_else_format = (char *)&text_buffer;
        sprintf(the_text, this_else_format, else_text_2);
    }
    draw_text(the_text, i, j, 0);
    j = j + 0x10;
    LoadStringA(app_instance, 0x8ad, &text_buffer, 0xff);
    first_row_9 = (char *)&text_buffer;
    draw_text(first_row_9, i, j, 0);
    j = j + 0x10;
    LoadStringA(app_instance, 0x8ae, &text_buffer, 0xff);
    second_row_2 = (char *)&text_buffer;
    draw_text(second_row_2, i, j, 0);
    j = j + 0x10;
    LoadStringA(app_instance, 0x8af, &text_buffer, 0xff);
    third_row_n = (char *)&text_buffer;
    draw_text(third_row_n, i, j, 0);
}
