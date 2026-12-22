// MATCH: exact
// Oracle function at virtual address 0x0047b800.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "staff.h"

extern unsigned char DAT_0067dc10;
extern unsigned char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern unsigned char DAT_0067dc2e;
extern char DAT_0067dc40;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_00717f90;
extern char DAT_00717fe8;
extern char DAT_00718040;
extern char DAT_00718098;
void FUN_00406e20(int param_1);
void FUN_00407470();
int FUN_00441770(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ff50(int param_1);
void FUN_00450010(int param_1);
void FUN_0047a030();
void FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
void FUN_0047b670(void);
void restore_area(int p1, int row, int width, int height);
char *FUN_004a6370(int param_1);
int rand();
int sprintf();

void FUN_0047b800(void)
{
    struct {
        char *fmt1;
        char *msg;
        int iVar2;
        char *arg0;
        char *fmt0;
        char buf[300];
    } s;

    switch (panel_control) {
    case 0:
        LoadStringA(app_instance, 0x1f73, &text_buffer, 0xff);
        s.fmt0 = &text_buffer;
        sprintf(s.buf, s.fmt0,
            FUN_004a6370(*(unsigned int *)(&DAT_0067dc40 + (unsigned int)DAT_0067dc25 * 4)),
            (&DAT_0067dc10)[DAT_0067dc25]);
        LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
        s.arg0 = &text_buffer;
        if (FUN_0044d760(main_window, s.buf, s.arg0, 4) == 6) {
            FUN_00406e20(0);
            FUN_00450010(FUN_0044ff50(DAT_0069c99c + 0x14));
            FUN_0047b0f0((&DAT_0067dc30)[DAT_0067dc25], (int)player_team, DAT_0069c99c,
                *(unsigned int *)(&DAT_0067dc40 + (unsigned int)DAT_0067dc25 * 4),
                (&DAT_0067dc10)[DAT_0067dc25]);
            DAT_006b3d28 = 1;
            restore_area(*(unsigned int *)(&DAT_00717f90 + DAT_0069c99c * 4),
                *(unsigned int *)(&DAT_00717fe8 + DAT_0069c99c * 4),
                *(unsigned int *)(&DAT_00718040 + DAT_0069c99c * 4),
                *(unsigned int *)(&DAT_00718098 + DAT_0069c99c * 4));
            FUN_0047a030();
        }
        else {
            if (((rand() * 2) / 0x7fff == 0) &&
                (0 < commercial_managers[FUN_00441770((int)player_team)].morale)) {
                s.iVar2 = FUN_00441770((int)player_team);
                (commercial_managers[s.iVar2].morale)--;
            }
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            s.msg = &title_buffer;
            LoadStringA(app_instance, 0x1ef4, &text_buffer, 0xff);
            s.fmt1 = &text_buffer;
            FUN_0044d760(main_window, s.fmt1, s.msg, 0);
        }
        break;
    case 1:
        FUN_00406e20(0);
        break;
    default:
        if ((&DAT_0067dc2e)[panel_control] != 0xff) {
            DAT_0067dc25 = panel_control - 2;
            FUN_0047b670();
            FUN_00407470();
        }
        break;
    }
}
