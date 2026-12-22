// MATCH: exact
// Oracle function at virtual address 0x004f1110.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_0069c874;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069df02;
extern char engine_names;
extern unsigned char text_buffer;
extern short player_team;
extern signed char text_colour;
extern char DAT_006e8b10;
extern char DAT_006e8b2e;
extern char DAT_006e8b30;
extern int app_instance;
extern char DAT_0071b2b8;
extern char DAT_0071b2bc;
extern char DAT_0071b2c0;
extern unsigned char *PTR_DAT_0071ce00;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int FUN_004f16f0(int param_1);
int sprintf();

void FUN_004f1110(void)
{
    struct frame {
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int scan;
        int driver;
        int outer;
        int y;
        int x;
        int helper;
        char local_4c [68];
        int count;
    } f;

    f.outer = 0;
    f.y = 0x43;
    FUN_0040bd30(0x26);
    FUN_00429f90();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    f.x = draw_panel_text(f.slot0, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a32, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_panel_text(f.slot1, f.x, 0x35, 6, 0xb);
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_panel_text(f.slot2, 0xe4, f.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    sprintf(f.local_4c, f.slot3, (unsigned int)DAT_0069c874);
    draw_panel_text(f.local_4c, 0x140, f.y, 0, 0xdc);
    f.x = 0x18b;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    draw_panel_text(f.slot4, f.x, f.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    f.slot5 = &text_buffer;
    draw_panel_text(f.slot5, f.x, f.y + 0xc, 0, 0xdc);
    LoadStringA(app_instance, 0x22f3, &text_buffer, 0xff);
    f.slot6 = &text_buffer;
    draw_panel_text(f.slot6, 0x1d2, f.y, 0, 0xdc);
    LoadStringA(app_instance, 0x22f4, &text_buffer, 0xff);
    f.slot7 = &text_buffer;
    draw_panel_text(f.slot7, 0x1d2, f.y + 0xc, 0, 0xdc);
    f.y = f.y + 0x19;
    for (; f.outer < 5; f.outer = f.outer + 1) {
        if (teams[player_team].fuel_supplier == f.outer) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text((&PTR_DAT_0071ce00)[*(short *)(&DAT_006e8b2e + f.outer * 0x24)], 0xe4, f.y, 0,
            (int)(signed char)text_colour);
        if (teams[player_team].fuel_supplier == f.outer) {
            sprintf(f.local_4c, &DAT_0071b2b8, teams[player_team].fuel_cost);
        }
        else {
            sprintf(f.local_4c, &DAT_0071b2bc, *(unsigned int *)(&DAT_006e8b30 + f.outer * 0x24));
        }
        draw_text(f.local_4c, 0x14f, f.y, (int)(signed char)text_colour);
        f.count = 0;
        for (f.driver = 0; f.driver < 0xd; f.driver = f.driver + 1) {
            if ((teams[f.driver].control != 2) &&
                (teams[f.driver].fuel_supplier == f.outer)) {
                f.count = f.count + 1;
            }
        }
        f.helper = FUN_004f16f0((int)player_team);
        sprintf(f.local_4c, &DAT_0071b2c0, f.count);
        draw_panel_text(f.local_4c, 0x195, f.y, 0, (int)(signed char)text_colour);
        if ((f.helper < 0x10) && ((int)(char)(&DAT_0069df02)[f.helper * 0x20] == f.outer)) {
            draw_text(&engine_names + (char)(&DAT_0069def0)[f.helper * 0x20] * 0x14, 0x1d2, f.y, 0);
        }
        else {
            f.scan = 0;
            while (((int)(char)(&DAT_0069df02)[f.scan * 0x20] != f.outer) && (f.scan < 0x10)) {
                f.scan = f.scan + 1;
            }
            if (f.scan >= 0x10) {
                LoadStringA(app_instance, 0x22f5, &text_buffer, 0xff);
                f.slot8 = &text_buffer;
                draw_text(f.slot8, 0x1d2, f.y, 0);
            }
            else {
                draw_text(&engine_names + (char)(&DAT_0069def0)[f.scan * 0x20] * 0x14, 0x1d2, f.y, 0);
            }
        }
        f.y = f.y + 0x26;
    }
    if (teams[player_team].fuel_supplier != 5) {
        FUN_004f05b0(teams[player_team].fuel_supplier,
            &DAT_006e8b10 + (unsigned int)teams[player_team].fuel_supplier * 0x24,
            teams[player_team].fuel_races_left);
    }
    else {
        FUN_004f05b0(0xffffffff, 0, 0);
    }
}
