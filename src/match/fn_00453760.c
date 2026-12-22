// MATCH: exact
// Oracle function at virtual address 0x00453760.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern short DAT_00645d02;
extern int DAT_0069c998;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int DAT_006e8b04;
extern int main_window;
extern int app_instance;
extern int panel_control;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00452cb0(void);
int FUN_00452f10(unsigned int param_1, int param_2);
int FUN_004c0fd0(int param_1, int param_2);
int FUN_004c3df0(void);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_00504890();

void FUN_00453760(void)
{
    struct {
        int cache2;
        int cache1;
        int saved;
    } f;

    switch (panel_control) {
    case 1:
        FUN_00406e20(4);
        FUN_00452cb0();
        break;
    case 0:
        FUN_00406e20(0);
        FUN_004de2e0((int)player_team, 0, 0xe, 6, DAT_006e8b04, 0xffffffff);
        LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
        f.cache1 = (int)&title_buffer;
        LoadStringA(app_instance, 0x2227, &text_buffer, 0xff);
        f.cache2 = (int)&text_buffer;
        FUN_0044d760(main_window, f.cache2, f.cache1, 0);
        if (DAT_00645d02 == 10) {
            FUN_004c0fd0((int)player_team, DAT_006e8b04);
            FUN_004c3df0();
            FUN_00504890((int)player_team, 5, DAT_006e8b04);
        }
        else {
            teams[player_team].engine_races_left = (unsigned char)DAT_006e8b04;
            DAT_0069c998 = (int)player_team;
            DAT_006e8b04 = (unsigned int)teams[player_team].engine;
            FUN_0044ead0(0);
            FUN_00504890((int)player_team, 9, teams[player_team].engine_races_left);
        }
        break;
    default:
        f.saved = DAT_006e8b04;
        DAT_006e8b04 = panel_control - 2;
        FUN_00452f10(f.saved, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
