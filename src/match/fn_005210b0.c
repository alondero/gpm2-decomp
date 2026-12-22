// MATCH: exact
// Oracle function at virtual address 0x005210b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "result.h"
#include "car.h"
#include "team.h"

extern char car_incident;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned char DAT_0071c318;
extern char s___2d__0071c310[];
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int FUN_00521d40(unsigned int param_1, char *text);
int sprintf();

void draw_retirements_page(void)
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
        int car;
        int i;
        int y;
        int x;
        char text[152];
        unsigned int local_8;
    } f;
    f.i = 0;
    f.local_8 = 0;
    draw_page_background(0x68);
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
    for (; f.i < 0x1a; f.i++) {
        if (race_results[f.i].team != -1) {
            if (f.i >= 0xd) {
                f.x = 0x145;
            }
            else {
                f.x = 7;
            }
            if (f.i >= 0xd) {
                f.local_ec = (f.i - 0xd) * 0x10;
            }
            else {
                f.local_ec = f.i << 4;
            }
            f.y = f.local_ec + 0x98;
            for (f.car = 0; f.car < 0x27; f.car++) {
                if ((cars[f.car].driver + 0) == race_results[f.i].driver) {
                    break;
                }
            }
            if (0x27 <= f.car) {
                continue;
            }
            {
                if ((cars[f.car].state == 0x82) ||
                    ((&car_incident)[f.car] != 0)) {
                    text_colour = 100;
                }
                else {
                    text_colour = 0xb;
                }
                if (teams[cars[f.car].team].control == 1) {
                    text_colour = 0xdc;
                }
                sprintf(f.text, s___2d__0071c310, f.i + 1);
                draw_text(f.text, f.x, f.y, 0);
                draw_text(driver_name((int)race_results[f.i].driver), f.x + 0x16, f.y, 0);
                draw_text(&team_names +
                    (unsigned int)teams[race_results[f.i].team].name *
                    0x14, f.x + 0x87, f.y, 0);
                if ((cars[f.car].state == 0x82) ||
                    ((&car_incident)[f.car] != 0)) {
                    FUN_00521d40((int)(char)(&car_incident)[f.car], f.text);
                }
                else {
                    LoadStringA(app_instance, 0x2333, &text_buffer, 0xff);
                    f.slot10 = &text_buffer;
                    sprintf(f.text, f.slot10);
                }
                draw_text(f.text, f.x + 0xdf, f.y, 0);
                sprintf(f.text, &DAT_0071c318, (int)race_results[f.i].laps);
                draw_text(f.text, (f.x + 0x12e) - text_width(f.text, 0), f.y, 0);
            }
        }
    }
}
