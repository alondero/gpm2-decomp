// MATCH: exact
// Oracle function at virtual address 0x0040fda0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int DAT_005caf60;
extern char commentary_text;
extern char DAT_0069ced4;
extern char DAT_0069cee7;
extern short DAT_0069cefa;
extern short DAT_0069cefc;
extern short DAT_0069cefe;
extern int DAT_0069cf08;
extern char DAT_0069eb5a;
extern char DAT_0069eccc;
extern char DAT_0069f050;
extern char DAT_0069f16c;
extern char DAT_006ba644;
extern short player_team;
extern int panel_control;
extern char DAT_00715f80;
extern char DAT_007191f0;
extern char s_WAVTEST_TXT_00715b20[];
int draw_panel_control(int param_1, unsigned char param_2);
int close_panel(unsigned char param_1);
int refresh_panel(void);
unsigned int change_cash(int param_1, int param_2);
int FUN_0040d630(int param_1);
int FUN_0040fbc0(void);
int FUN_00410350(void);
int FUN_004b2e70(int param_1, int param_2);
unsigned int FUN_004bf7b0(int param_1, int param_2);
int newest_part(int param_1, int param_2);

void FUN_0040fda0(void)
{
    struct frame {
        int row;
        int hfile;
        int cache1;
        int cache2;
        int inner;
    } f;

    f.row = 0;
    f.cache1 = (int)player_team;
    f.cache2 = (int)player_team;
    if (((panel_control < 5) && (0 < panel_control)) || (6 < panel_control)) {
        MessageBeep(0);
    }
    switch(panel_control) {
    case 0:
        close_panel(0);
        FUN_0040d630(1);
        break;
    case 1:
        for (; f.row < 0x13; f.row = f.row + 1) {
            if (FUN_004bf7b0((int)player_team, f.row) == 0) {
                f.inner = newest_part((int)player_team, f.row);
                if (f.inner < (int)((unsigned char)(&DAT_00715f80)[f.row] - 1)) {
                    *(&DAT_0069f16c + (((player_team * 0xe78 * 1) + (f.inner + 1 | 0)) + f.row * 0x10)) = (unsigned char)(f.inner + 1);
                }
            }
        }
        break;
    case 2:
        for (; f.row < 0x13; f.row = f.row + 1) {
            for (f.inner = 0; f.inner < (int)(unsigned int)(unsigned char)(&DAT_00715f80)[f.row]; f.inner = f.inner + 1) {
                *(&DAT_0069f16c + ((player_team * 0xe78 + (f.inner | 0)) + f.row * 0x10)) = (unsigned char)f.inner;
            }
        }
        break;
    case 3:
        for (; f.row < 6; f.row = f.row + 1) {
            teams[player_team].facility_state[f.row] = 2;
        }
        break;
    case 4:
        for (; f.row < 0x13; f.row = f.row + 1) {
            *(char *)((int)&DAT_0069ced4 + f.row) = (unsigned char)(&DAT_00715f80)[f.row] - 1;
            (&DAT_0069cee7)[f.row] = *(unsigned char *)((int)&DAT_0069ced4 + f.row);
        }
        DAT_0069cefa = 0;
        DAT_0069cefc = 0;
        DAT_0069cefe = DAT_0069cefc;
        DAT_0069cf08 = 0;
        break;
    case 6:
        change_cash((int)player_team, 5000000);
        FUN_00410350();
        refresh_panel();
        break;
    case 5:
        change_cash((int)player_team, -5000000);
        FUN_00410350();
        refresh_panel();
        break;
    case 7:
        for (f.row = 0; f.row < 0x1a; f.row = f.row + 1) {
            teams[player_team].sponsor_interest[f.row] = 0xffff;
        }
        break;
    case 8:
        f.hfile = _lopen(s_WAVTEST_TXT_00715b20, 0);
        if (f.hfile == -1) goto switch_done;
        _hread(f.hfile, &commentary_text, 100);
        _lclose(f.hfile);
        DAT_007191f0 = 1;
        DAT_005caf60 = 0;
        FUN_004b2e70(0x32, 0);
        DAT_007191f0 = 0;
        break;
    case 9:
        for (f.row = 0; f.row < 9; f.row = f.row + 1) {
            if ((int)teams[player_team].line_progress[f.row] < 0x5a) {
                teams[player_team].line_progress[f.row] =
                    teams[player_team].line_progress[f.row] + '\n';
            }
            else {
                teams[player_team].line_progress[f.row] = 100;
            }
        }
        break;
    case 10:
        DAT_006ba644 = 1 - (unsigned char)DAT_006ba644;
        FUN_0040fbc0();
        draw_panel_control(10, 0);
    default:
        break;
    }
switch_done:
    ;
}
