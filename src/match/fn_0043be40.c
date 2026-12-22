// MATCH: exact
// Oracle function at virtual address 0x0043be40.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "team.h"

extern int page_choice_1;
extern int DAT_006b7428;
extern int DAT_006b7430;
extern int panel_y;
extern char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int panel_flags;
extern short _DAT_00716256;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_team_selection_panel(void);
int team_selection_panel_action(void);
int add_customise_buttons(unsigned char param_1);
unsigned int compare_unsigned();
int qsort();

#pragma pack(push, 1)
struct sort_entry {
    unsigned int score;
    unsigned char value;
    unsigned char unused;
};
struct frame {
    int ff;
    struct sort_entry entries[13];
    unsigned char unused[6];
    int local_10;
    unsigned char local_c[8];
};
#pragma pack(pop)

void show_team_selection_panel(void)
{
    struct frame s;

    s.local_10 = 0;
    s.local_c[0] = 2;
    s.local_c[1] = 5;
    s.local_c[2] = 7;
    s.local_c[3] = 10;
    s.local_c[4] = 0xc;
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        s.entries[s.local_10].value = (unsigned char)s.local_10;
        s.entries[s.local_10].score = (unsigned int)teams[s.local_10].last_position;
    }
    qsort(s.entries, 0xd, 6, compare_unsigned);
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        (&DAT_006b7430)[s.local_10] = (unsigned int)s.entries[s.local_10].value;
    }
    page_choice_1 = (&DAT_006b7428)[s.local_c[_DAT_00716256]];
    LoadStringA(app_instance, 0x1ac3, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    open_panel(s.ff, 0x158, 0x186, 0, draw_team_selection_panel, team_selection_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
        add_panel_hotspot((&DAT_006b7430)[s.local_10] + 2, 0x12, s.local_10 * 0x11 + 0x1e, panel_width - 0x24, 0x10
            );
    }
    show_panel(0);
}
