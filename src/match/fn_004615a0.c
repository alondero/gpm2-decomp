// MATCH: exact
// Oracle function at virtual address 0x004615a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int DAT_0069c994;
extern char DAT_006b3d28;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_00717698;
int FUN_00406770(int param_1);
int FUN_00406e20(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_00450270(int param_1, int param_2);
int FUN_00461290(void);
int FUN_00473090(int param_1, int param_2, unsigned int param_3, int param_4);
int book_payment(unsigned int param_1, int param_2, int param_3);
char *FUN_004a6370(int param_1);
int sprintf();

void FUN_004615a0(void)
{
#pragma pack(push, 1)
    struct {
        int vv;
        int ii;
        int ff;
        int local_d4;
        char local_cc [200];
    } _f;
#pragma pack(pop)

    _f.local_d4 = 0;
    switch (panel_control) {
    case 0:
        FUN_00406e20(0);
        break;
    default:
        if (ui_mode == '\n') {
            DAT_0069c994 = panel_controls[panel_control].value;
        }
        else {
            DAT_0069c994 = page_controls[active_control].value;
        }
        FUN_00406770(0);
        break;
    case 1:
        LoadStringA(app_instance, DAT_0069c994 + 0x1cca, &title_buffer, 0xff);
        _f.ff = (int)&title_buffer;
        LoadStringA(app_instance, 0x1cdb, &text_buffer, 0xff);
        _f.ii = (int)&text_buffer;
        sprintf(_f.local_cc, _f.ii, _f.ff, FUN_004a6370(*(unsigned int *)(&DAT_00717698 + DAT_0069c994 * 4)));
        LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
        _f.vv = (int)&text_buffer;
        if (FUN_0044d760(main_window, _f.local_cc, _f.vv, 4) == 6) {
            DAT_006b3d28 = 1;
            book_payment((int)player_team, 0x1c, *(unsigned int *)(&DAT_00717698 + DAT_0069c994 * 4));
            teams[player_team].facility_state[DAT_0069c994] = 0;
            FUN_00406e20(4);
            FUN_00473090(DAT_0069c994 + 4, DAT_0069c994 + 4, 0, 0);
            FUN_00450270(DAT_0069c994 + 4, 0);
            FUN_0044ead0(4);
            FUN_00461290();
        }
        break;
    }
}
