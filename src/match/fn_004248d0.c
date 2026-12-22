// MATCH: exact
// Oracle function at virtual address 0x004248d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
#undef strcpy
#include "team.h"

extern short page_context;
extern char team_names;
extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eef5;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern char DAT_00715efc;
extern unsigned char *manager_names;
extern char s_peracc_pcx_00715ef0[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_department_head(unsigned int kind, unsigned int team);
char * trim_name(char *name, char *trimmed);
int FUN_004cd6a0();
int sprintf();
int strcat();
int strchr();
int strcpy();

void draw_letter_page(void)
{
    char *slot2_3;
    UINT oldid_m;
    char *slot1_3;
    int oldcount_2;
    char *slot0_3;
    int the_count;
    int the_skill;
    char *rowptr_2;
    int this_saved;
    int i;
    int switchval_2;
    UINT stringid_2;
    char this_text[200];

    i = 0x41;
    this_saved = panel_x;
    panel_x = 0x6e;
    panel_y = 0x19;
    text_colour = 0xb;
    load_backdrop(s_peracc_pcx_00715ef0, 0x34);
    LoadStringA(app_instance, 0x1979, &text_buffer, 0xff);
    slot0_3 = &text_buffer;
    strcpy(this_text, slot0_3);
    trim_name((&manager_names)[teams[player_team].manager],
        strchr(this_text, 0));
    strcat(this_text, &DAT_00715efc);
    text_colour = 0xb;
    draw_text(this_text, panel_x + 0x1e, 0x32, 0);
    the_skill = (unsigned char)(&DAT_0069eee4)[(staff_kind - 4) * 0x34 + player_team * 0xe78];
    rowptr_2 = &DAT_0069eb30 + (staff_kind - 4) * 0x34 + player_team * 0xe78 + 0x3c6;
    switchval_2 = (unsigned char)(&DAT_0069eef5)[(staff_kind - 4) * 0x34 + player_team * 0xe78];
    if (page_context == 10) {
        FUN_004cd6a0((int)player_team, (int)staff_kind,
            find_department_head((int)staff_kind, (int)player_team), the_skill);
    }
    switch(switchval_2) {
    case 0:
    case 1:
        the_count = 5;
        stringid_2 = 0x36f;
        break;
    case 2:
    case 3:
        the_count = 4;
        stringid_2 = 0x368;
        break;
    case 4:
    case 5:
        the_count = 2;
        stringid_2 = 0x360;
        break;
    case 6:
    case 7:
        the_count = 3;
        stringid_2 = 0x35a;
        break;
    case 8:
    case 9:
        the_count = 4;
        stringid_2 = 0x353;
        break;
    }
    text_colour = 0xb;
    while ((oldcount_2 = the_count--) > 0) {
        oldid_m = stringid_2++;
        LoadStringA(app_instance, oldid_m, &text_buffer, 0xff);
        slot1_3 = &text_buffer;
        sprintf(this_text, slot1_3,
            &team_names + (unsigned int)teams[player_team].name * 0x14);
        i = i + 0x10;
        draw_text(this_text, panel_x + 0x1e, i, 0);
    }
    i = i + 0x10;
    i = i + 0x10;
    LoadStringA(app_instance, 0x197a, &text_buffer, 0xff);
    slot2_3 = &text_buffer;
    draw_text(slot2_3, panel_x + 0x1e, i, 0);
    i = i + 0x10;
    draw_coloured_panel_text(rowptr_2, 0x50, i, 0xb);
    panel_x = this_saved;
}
