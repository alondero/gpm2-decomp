// MATCH: exact
// Oracle function at virtual address 0x0045d3f0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"
#include "staff.h"
#include "team.h"

extern int unused_0;
extern char DAT_00680410;
extern char DAT_00680600;
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern char DAT_006907de;
extern int DAT_006909dc;
extern short DAT_006909e4;
extern char DAT_006909e6;
extern unsigned char DAT_0069eb5d;
extern char DAT_006ac4d1;
extern char DAT_006ac4f0;
extern char DAT_006ad160;
extern char DAT_006b3d40;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern int main_window;
extern int graphics_buffer;
extern int app_instance;
extern char DAT_007179dc;
extern char DAT_007179e0;
extern char DAT_007179e4;
extern int _DAT_00645fca;
extern char s_continue_edy_007179bc[];
extern char s_tunnel1_wtd_007179b0[];
extern char s_windbutt_edy_007179cc[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int FUN_0045c0a0(int param_1);
int draw_wind_tunnel_page(void);
int wind_tunnel_page_action(void);
unsigned char * money_text(unsigned int param_1);
unsigned int FUN_004c17b0(int param_1, int param_2);
int sprintf();

void show_wind_tunnel_page(void)
{
    struct {
        int vv;
        int ff;
        HFILE hFile;
        char uVar1;
        char pad[3];
        char local_cc[200];
    } frame;

    if (teams[player_team].facility_state[3] != 2) {
        LoadStringA(app_instance, 0x1d24, &text_buffer, 0xff);
        frame.ff = (int)&text_buffer;
        sprintf(frame.local_cc, frame.ff, money_text(50000));
        LoadStringA(app_instance, 0x1d25, &text_buffer, 0xff);
        frame.vv = (int)&text_buffer;
        if (show_message(main_window, frame.local_cc, frame.vv, 4) == 7) {
            return;
        }
    }
    FUN_004c17b0((int)player_team, 0x32);
    frame.uVar1 = current_track.wing_angle;
    current_track.wing_angle = 1;
    _DAT_00645fca = 0;
    FUN_0045c0a0(0);
    current_track.wing_angle = frame.uVar1;
    frame.hFile = _lopen(s_tunnel1_wtd_007179b0, 0);
    _lread(frame.hFile, &DAT_006907de, 2);
    _lread(frame.hFile, &DAT_00680600, 0x960);
    _lclose(frame.hFile);
    DAT_006909e6 = 0;
    DAT_006909e4 = 0;
    DAT_006909dc = 0;
    DAT_00680410 = 0x1e - ((&DAT_006ac4f0)[(find_engineer((int)player_team) + 0) * 0x4c] +
        (&DAT_006ad160)[(find_mechanic((int)player_team) + 0) * 0x4c] +
        (char)designers[find_designer((int)player_team)].ability);
    DAT_00680410 = 0;
    DAT_00680f80 = 0;
    DAT_00680f7c = DAT_00680f80;
    control_pictures = graphics_buffer;
    load_file(s_continue_edy_007179bc, graphics_buffer, 0x14a0);
    load_file(s_windbutt_edy_007179cc, control_pictures + 0x14a0, 0x2940);
    open_page(draw_wind_tunnel_page, wind_tunnel_page_action, ignore_key);
    add_control(0, &DAT_007179dc, 0x23a, 0x199, 4, 0x400d, 0, 1, 0);
    add_control(0, &DAT_007179e0, 0x1ae, 0x199, 4, 0x20, 0, 3, 0);
    add_control(0, &DAT_007179e4, 500, 0x199, 4, 0x401b, 0, 5, 0);
    FUN_0044e980(0, 0x1e7, 0x14, 0x41, 0x49);
    FUN_0044e980(0, 0x22d, 0x14, 0x41, 0x49);
    add_icon_bar();
    show_page(0);
}
