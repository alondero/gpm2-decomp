// MATCH: exact
// Oracle function at virtual address 0x00472a20.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern int unused_0;
extern char DAT_00680398;
extern char DAT_00680399;
extern char DAT_0068039a;
extern char DAT_0069ec20;
extern char DAT_0069ec24;
extern char DAT_0069ec28;
extern char DAT_006adb8b;
extern char DAT_006b3d28;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
extern char DAT_00717cd0;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
int find_driver(unsigned int param_1, unsigned int param_2);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
int FUN_00472f60(int param_1, int param_2);
int FUN_00474f00(unsigned int param_1);
int FUN_004d8450(int param_1, int param_2);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);

void FUN_00472a20(void)
{
    struct {
        int text4;
        int title4;
        int text3;
        int title3;
        int text2;
        int title2;
        int result;
    } frame;

    switch(active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        DAT_00717cd0 = 0;
        if ((((&DAT_0069ec20)[player_team * 0xe78] != DAT_00680398) ||
            ((&DAT_0069ec24)[player_team * 0xe78] != DAT_00680399)) ||
            ((&DAT_0069ec28)[player_team * 0xe78] != DAT_0068039a)) {
            FUN_004d8450((int)player_team, 10);
            FUN_004de2e0((int)player_team, 0, 10, 0x14, 0xffffffff);
        }
        FUN_0040b0a0();
        break;
    case 2:
    case 5:
    case 8:
        if (find_driver((int)player_team, (active_control - 2) / 3) != 0) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            frame.title2 = (int)&title_buffer;
            LoadStringA(app_instance, 0x223d, &text_buffer, 0xff);
            frame.text2 = (int)&text_buffer;
            FUN_0044d760(main_window, (char *)frame.text2, (char *)frame.title2, 0);
        }
        break;
    case 3:
    case 6:
    case 9:
        frame.result = find_driver((int)player_team, (active_control + 1) / 5);
        if ((frame.result != 0) && ((char)drivers[frame.result - 1].field_6b != 0)) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            frame.title3 = (int)&title_buffer;
            LoadStringA(app_instance, 0x2413, &text_buffer, 0xff);
            frame.text3 = (int)&text_buffer;
            FUN_0044d760(main_window, (char *)frame.text3, (char *)frame.title3, 0);
        }
        else {
            if ((frame.result != 0) ||
                (((&DAT_0069ec20)[player_team * 0xe78 + ((active_control + 1) / 5) * 4] & 2) == 2)) {
                *(unsigned int *)(&DAT_0069ec20 + (active_control + 1) / 5 * 4 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069ec20 + (active_control + 1) / 5 * 4 + player_team * 0xe78) ^ 2;
                FUN_00474f00((int)player_team);
                FUN_00472f60(active_control, 0);
                FUN_0044ead0(0);
                DAT_006b3d28 = 1;
            }
        }
        break;
    case 4:
    case 7:
    case 10:
        frame.result = find_driver((int)player_team, active_control / 5);
        if ((frame.result != 0) && ((char)drivers[frame.result - 1].field_6b != 0)) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            frame.title4 = (int)&title_buffer;
            LoadStringA(app_instance, 0x2413, &text_buffer, 0xff);
            frame.text4 = (int)&text_buffer;
            FUN_0044d760(main_window, (char *)frame.text4, (char *)frame.title4, 0);
        }
        else {
            if ((frame.result != 0) ||
                (((&DAT_0069ec20)[player_team * 0xe78 + (active_control / 5) * 4] & 4) == 4)) {
                *(unsigned int *)(&DAT_0069ec20 + active_control / 5 * 4 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069ec20 + active_control / 5 * 4 + player_team * 0xe78) ^ 4;
                FUN_00474f00((int)player_team);
                FUN_00472f60(active_control, 0);
                FUN_0044ead0(0);
                DAT_006b3d28 = 1;
            }
        }
        break;
    default:
        DAT_00717cd0 = 0;
        if ((((&DAT_0069ec20)[player_team * 0xe78] != DAT_00680398) ||
            ((&DAT_0069ec24)[player_team * 0xe78] != DAT_00680399)) ||
            ((&DAT_0069ec28)[player_team * 0xe78] != DAT_0068039a)) {
            FUN_004d8450((int)player_team, 10);
            FUN_004de2e0((int)player_team, 0, 10, 0x14, 0xffffffff);
            DAT_006b3d28 = 1;
        }
        FUN_00450ad0();
        break;
    }
}
