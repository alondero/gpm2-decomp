// MATCH: exact
// Oracle function at virtual address 0x005210b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"
#include "team.h"

extern char DAT_00647460;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0066dc44;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned char DAT_0071c318;
extern char s___2d__0071c310[];
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int text_width(int param_1, unsigned int param_2);
unsigned char * driver_name(int param_1);
int FUN_0040bd30(char param_1);
int FUN_00521d40(unsigned int param_1, char *param_2);
int sprintf();

void FUN_005210b0(void)
{
    struct {
        char *slot10;
        int local_ec;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int local_b0;
        int local_ac;
        int local_dc;
        int local_a4;
        char local_a0[152];
        unsigned int local_8;
    } f;
    f.local_ac = 0;
    f.local_8 = 0;
    FUN_0040bd30(0x68);
    text_colour = 10;
    LoadStringA(app_instance, 0x23ae, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    draw_centred_text(f.slot0, 0x13e, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x23ae, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_centred_text(f.slot1, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    draw_text(f.slot3, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    draw_text(f.slot4, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.slot5 = &text_buffer;
    draw_text(f.slot5, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
    f.slot6 = &text_buffer;
    draw_text(f.slot6, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
    f.slot7 = &text_buffer;
    draw_text(f.slot7, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.slot8 = &text_buffer;
    draw_text(f.slot8, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.slot9 = &text_buffer;
    draw_text(f.slot9, 0x263, 0x88, 0);
    for (; f.local_ac < 0x1a; f.local_ac++) {
        if ((&DAT_0066dc42)[f.local_ac * 7] != -1) {
            if (f.local_ac >= 0xd) {
                f.local_a4 = 0x145;
            }
            else {
                f.local_a4 = 7;
            }
            if (f.local_ac >= 0xd) {
                f.local_ec = (f.local_ac - 0xd) * 0x10;
            }
            else {
                f.local_ec = f.local_ac << 4;
            }
            f.local_dc = f.local_ec + 0x98;
            for (f.local_b0 = 0; f.local_b0 < 0x27; f.local_b0++) {
                if ((cars[f.local_b0].driver + 0) == (&DAT_0066dc40)[f.local_ac * 7]) {
                    break;
                }
            }
            if (0x27 <= f.local_b0) {
                continue;
            }
            {
                if ((cars[f.local_b0].state == 0x82) ||
                    ((&DAT_00647460)[f.local_b0] != 0)) {
                    text_colour = 100;
                }
                else {
                    text_colour = 0xb;
                }
                if (teams[cars[f.local_b0].team].control == 1) {
                    text_colour = 0xdc;
                }
                sprintf(f.local_a0, s___2d__0071c310, f.local_ac + 1);
                draw_text(f.local_a0, f.local_a4, f.local_dc, 0);
                draw_text(driver_name((int)(short)(&DAT_0066dc40)[f.local_ac * 7]), f.local_a4 + 0x16, f.local_dc, 0);
                draw_text(&team_names +
                    (unsigned int)teams[(short)(&DAT_0066dc42)[f.local_ac * 7]].name *
                    0x14, f.local_a4 + 0x87, f.local_dc, 0);
                if ((cars[f.local_b0].state == 0x82) ||
                    ((&DAT_00647460)[f.local_b0] != 0)) {
                    FUN_00521d40((int)(char)(&DAT_00647460)[f.local_b0], f.local_a0);
                }
                else {
                    LoadStringA(app_instance, 0x2333, &text_buffer, 0xff);
                    f.slot10 = &text_buffer;
                    sprintf(f.local_a0, f.slot10);
                }
                draw_text(f.local_a0, f.local_a4 + 0xdf, f.local_dc, 0);
                sprintf(f.local_a0, &DAT_0071c318, (int)(short)(&DAT_0066dc44)[f.local_ac * 7]);
                draw_text(f.local_a0, (f.local_a4 + 0x12e) - text_width(f.local_a0, 0), f.local_dc, 0);
            }
        }
    }
}
