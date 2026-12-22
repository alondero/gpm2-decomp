// MATCH: exact
// Oracle function at virtual address 0x00419000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

extern int network_mode;
extern int DAT_0069c994;
extern char DAT_006b3d28;
extern int DAT_006b7414;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int FUN_00406e20(unsigned char param_1);
int FUN_00413200(void);
int FUN_0042b430(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int book_payment(unsigned int param_1, int param_2, int param_3);

void FUN_00419000(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    switch (panel_control) {
    case 0: {
            if (drivers[DAT_0069c994].seat == 2) {
                LoadStringA(app_instance, 0x12e, &title_buffer, 0xff);
                pp = (int)&title_buffer;
                LoadStringA(app_instance, 0x2768, &text_buffer, 0xff);
                mm = (int)&text_buffer;
                FUN_0044d760(main_window, mm, pp, 0);
            }
            if (DAT_006b7414 < (unsigned int)teams[player_team].cash) {
                FUN_00406e20(4);
                book_payment((int)player_team, 0xe, DAT_006b7414);
                teams[player_team].field_772++;

                drivers[DAT_0069c994].team = 0xe;
                drivers[DAT_0069c994].field_6a = 0;
                drivers[DAT_0069c994].field_6b = 0;
                FUN_0042b430();
                FUN_00413200();
                DAT_006b3d28 = 1;
            }
            else {
                FUN_00406e20(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                jj = (int)&title_buffer;
                LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
                ww = (int)&text_buffer;
                FUN_0044d760(main_window, ww, jj, 0);
            }
        }
        break;
    case 1:
        FUN_00406e20(0);
        if (network_mode != 0) {
            FUN_0044ead0(0);
        }
        break;
    }
}
