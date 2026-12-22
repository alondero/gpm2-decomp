// MATCH: exact
// Oracle function at virtual address 0x00460c70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_width;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00460e50(void);
int FUN_00460f80(void);
int FUN_00461830(int param_1);

void FUN_00460c70(void)
{
    int iVar1;

    int local_c;
    int local_8;
    int ff;
    int cc;
    int ss;

    local_8 = 0;
    local_c = 0x32;
    if (FUN_00461830((int)(&player_team)[0]) == 0) {
        show_area(0, 0, 0x280, 0x1cc);
        LoadStringA(app_instance, 0x1cd4, &title_buffer, 0xff);
        iVar1 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1f12, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        FUN_0044d760(main_window, ff, iVar1, 0);
    }
    else {
        DAT_0069c994 = -1;
        DAT_0069c998 = 0;
        LoadStringA(app_instance, 0x2432, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        FUN_00405b30(ss, 0x140, 0xe0, 0, FUN_00460e50, FUN_00460f80);
        FUN_00405c90(1);
        LoadStringA(app_instance, 0x2772, &text_buffer, 0xff);
        cc = (int)&text_buffer;
        FUN_00405f00(0, cc, 0, 0, 2, 99, 1, 0, 0x5000);
        for (; local_8 < 6; local_8 = local_8 + 1) {
            if (teams[player_team].facility_state[local_8] == 0) {
                FUN_00406630(local_8, 0x12, local_c, panel_width - 0x24, 0x12);
                local_c = local_c + 0x12;
                if (DAT_0069c994 == -1) {
                    DAT_0069c994 = local_8;
                }
            }
        }
        FUN_00406770(0);
    }
}
