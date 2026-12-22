// MATCH: exact
// Oracle function at virtual address 0x00460f80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int DAT_0069c994;
extern char DAT_006b3d28;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_00717680;
void FUN_00406770(int param_1);
void FUN_00406e20(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_00460c70(void);
void book_payment(unsigned int param_1, int param_2, int param_3);
char * FUN_004a6370(int param_1);
int sprintf();

void FUN_00460f80(void)
{
    struct {
        int caption;
        int format;
        int entity;
        int low_format;
        int low_entity;
        int zero;
        char text[200];
    } f;

    f.zero = 0;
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
        if (teams[player_team].cash <
            *(unsigned int *)(&DAT_00717680 + DAT_0069c994 * 4)) {
            LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
            f.low_entity = (int)&title_buffer;
            LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
            f.low_format = (int)&text_buffer;
            FUN_0044d760(main_window, f.low_format, f.low_entity, 0);
        }
        else {
            LoadStringA(app_instance, DAT_0069c994 + 0x1cca, &title_buffer, 0xff);
            f.entity = (int)&title_buffer;
            LoadStringA(app_instance, 0x1cd5, &text_buffer, 0xff);
            f.format = (int)&text_buffer;
            sprintf(f.text, f.format, f.entity,
                FUN_004a6370(*(int *)(&DAT_00717680 + DAT_0069c994 * 4)), &title_buffer);
            LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
            f.caption = (int)&text_buffer;
            if (FUN_0044d760(main_window, f.text, f.caption, 4) == 6) {
                book_payment((int)player_team, 0x1b, *(int *)(&DAT_00717680 + DAT_0069c994 * 4));
                if (teams[player_team].cash != 0) {
                    teams[player_team].facility_state[DAT_0069c994] = 1;
                    teams[player_team].facility_races_left[DAT_0069c994] = 0x10;
                    DAT_006b3d28 = 1;
                }
                FUN_00406e20(4);
                if (teams[player_team].facility_state[DAT_0069c994] == 1) {
                    FUN_00450010(DAT_0069c994 + 4);
                }
                FUN_0044ead0(4);
                FUN_00460c70();
            }
        }
        break;
    }
}
