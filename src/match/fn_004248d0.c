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

extern short DAT_00645d02;
extern char team_names;
extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eef5;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int panel_x;
extern char DAT_006e9328;
extern int app_instance;
extern char DAT_00715efc;
extern unsigned char *manager_names;
extern char s_peracc_pcx_00715ef0[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int load_backdrop(char *param_1, unsigned int param_2);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
int FUN_004415c0(unsigned int param_1, unsigned int param_2);
char * trim_name(char *param_1, char *param_2);
int FUN_004cd6a0();
int sprintf();
int strcat();
int strchr();
int strcpy();

void FUN_004248d0(void)
{
    struct frame {
        char *slot2;
        UINT oldid;
        char *slot1;
        int oldcount;
        char *slot0;
        int count;
        int skill;
        char *rowptr;
        int saved;
        int y;
        int switchval;
        UINT stringid;
        char local_cc [200];
    } f;

    f.y = 0x41;
    f.saved = panel_x;
    panel_x = 0x6e;
    panel_y = 0x19;
    text_colour = 0xb;
    load_backdrop(s_peracc_pcx_00715ef0, 0x34);
    LoadStringA(app_instance, 0x1979, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    strcpy(f.local_cc, f.slot0);
    trim_name((&manager_names)[teams[player_team].manager],
        strchr(f.local_cc, 0));
    strcat(f.local_cc, &DAT_00715efc);
    text_colour = 0xb;
    draw_text(f.local_cc, panel_x + 0x1e, 0x32, 0);
    f.skill = (unsigned char)(&DAT_0069eee4)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78];
    f.rowptr = &DAT_0069eb30 + (DAT_006e9328 - 4) * 0x34 + player_team * 0xe78 + 0x3c6;
    f.switchval = (unsigned char)(&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + player_team * 0xe78];
    if (DAT_00645d02 == 10) {
        FUN_004cd6a0((int)player_team, (int)DAT_006e9328,
            FUN_004415c0((int)DAT_006e9328, (int)player_team), f.skill);
    }
    switch(f.switchval) {
    case 0:
    case 1:
        f.count = 5;
        f.stringid = 0x36f;
        break;
    case 2:
    case 3:
        f.count = 4;
        f.stringid = 0x368;
        break;
    case 4:
    case 5:
        f.count = 2;
        f.stringid = 0x360;
        break;
    case 6:
    case 7:
        f.count = 3;
        f.stringid = 0x35a;
        break;
    case 8:
    case 9:
        f.count = 4;
        f.stringid = 0x353;
        break;
    }
    text_colour = 0xb;
    while ((f.oldcount = f.count--) > 0) {
        f.oldid = f.stringid++;
        LoadStringA(app_instance, f.oldid, &text_buffer, 0xff);
        f.slot1 = &text_buffer;
        sprintf(f.local_cc, f.slot1,
            &team_names + (unsigned int)teams[player_team].name * 0x14);
        f.y = f.y + 0x10;
        draw_text(f.local_cc, panel_x + 0x1e, f.y, 0);
    }
    f.y = f.y + 0x10;
    f.y = f.y + 0x10;
    LoadStringA(app_instance, 0x197a, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, panel_x + 0x1e, f.y, 0);
    f.y = f.y + 0x10;
    draw_coloured_panel_text(f.rowptr, 0x50, f.y, 0xb);
    panel_x = f.saved;
}
