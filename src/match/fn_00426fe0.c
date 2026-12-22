// MATCH: exact
// Oracle function at virtual address 0x00426fe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char team_names;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00715f34;
extern char DAT_00715f38;
int draw_text();
unsigned char * driver_name(int param_1);
int FUN_00417310(int param_1, int param_2);
unsigned int FUN_0042b1d0(unsigned int param_1, unsigned int param_2);
int refresh_area(int a1, int a2, int a3, int a4);
int shade_control(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);
char *prefixed_money_text(int param_1, int param_2);
int last_name(int param_1);
int sprintf();

void FUN_00426fe0(int param_1, unsigned int param_2, unsigned int param_3)
{
    struct {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot0;
        char *slot1;
        int iVar1;
        unsigned int uVar2;
        int uVar3;
        char local_cc[200];
    } f;

    if ((param_1 == -1) || ((param_1 == 0x47) || (param_1 == 0x48))) {
    }
    else {
        text_colour = 100;
        f.iVar1 = draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14,
            0x1e, DAT_006b742c + 0xf, 0);
        if (drivers[page_choice_1].pays_to_drive != 0) {
            LoadStringA(app_instance, 0x2769, &text_buffer, 0xff);
            f.slot1 = &text_buffer;
            sprintf(f.local_cc, f.slot1, prefixed_money_text(&DAT_00715f34, param_2), param_3);
        }
        else {
            LoadStringA(app_instance, 0x19aa, &text_buffer, 0xff);
            f.slot0 = &text_buffer;
            sprintf(f.local_cc, f.slot0, prefixed_money_text(&DAT_00715f38, param_2), param_3);
        }
        DAT_006b742c = DAT_006b742c + 0xf;
        draw_text(f.local_cc, f.iVar1 + 10, DAT_006b742c, 0);
        text_colour = 0xb;
        f.uVar3 = driver_name(page_choice_1);
        f.iVar1 = draw_text(last_name(f.uVar3), 0x1e, DAT_006b742c + 0xf, 0);
        if (param_1 == 0x4b) {
            f.uVar2 = FUN_0042b1d0((int)player_team, page_choice_2);
            LoadStringA(app_instance, 0x3af5, &text_buffer, 0xff);
            f.slot2 = &text_buffer;
            sprintf(f.local_cc, f.slot2, f.uVar2);
            DAT_006b742c = DAT_006b742c + 0xf;
            draw_text(f.local_cc, f.iVar1 + 10, DAT_006b742c, 0);
        }
        else {
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, param_1 + 700, &text_buffer, 0xff);
            f.slot3 = &text_buffer;
            draw_text(f.slot3, f.iVar1 + 10, DAT_006b742c, 0);
        }
        if (FUN_00417310((int)player_team, page_choice_1) == 0) {
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(app_instance, 0x19ab, &text_buffer, 0xff);
            f.slot4 = &text_buffer;
            draw_text(f.slot4, f.iVar1 + 10, DAT_006b742c, 0);
            shade_control(DAT_006ba6e4 - 1, 0);
            FUN_00451620(DAT_006ba6e4 - 1, 1);
        }
        refresh_area(0x1e, 0xfa, 0x1c2, 0x1ea);
    }
}
