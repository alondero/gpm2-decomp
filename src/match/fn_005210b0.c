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
int retirement_reason(unsigned int incident, char *text);
int sprintf();

void draw_retirements_page(void)
{
    char *the_slot10;
    int local_3;
    char *slot9_2;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int this_car;
    int j;
    int i;
    int g;
    char this_text[152];
    unsigned int local_8;
    j = 0;
    local_8 = 0;
    draw_page_background(0x68);
    text_colour = 10;
    LoadStringA(app_instance, 0x23ae, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_centred_text(slot0_2, 0x13e, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x23ae, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_centred_text(slot1_2, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_text(slot2_2, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_text(slot3_2, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_text(slot4_2, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    slot5_2 = &text_buffer;
    draw_text(slot5_2, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
    slot6_2 = &text_buffer;
    draw_text(slot6_2, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_text(slot7_2, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    this_slot8 = &text_buffer;
    draw_text(this_slot8, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    slot9_2 = &text_buffer;
    draw_text(slot9_2, 0x263, 0x88, 0);
    for (; j < 0x1a; j++) {
        if (race_results[j].team != -1) {
            if (j >= 0xd) {
                g = 0x145;
            }
            else {
                g = 7;
            }
            if (j >= 0xd) {
                local_3 = (j - 0xd) * 0x10;
            }
            else {
                local_3 = j << 4;
            }
            i = local_3 + 0x98;
            for (this_car = 0; this_car < 0x27; this_car++) {
                if ((cars[this_car].driver + 0) == race_results[j].driver) {
                    break;
                }
            }
            if (0x27 <= this_car) {
                continue;
            }
            {
                if ((cars[this_car].state == 0x82) ||
                    ((&car_incident)[this_car] != 0)) {
                    text_colour = 100;
                }
                else {
                    text_colour = 0xb;
                }
                if (teams[cars[this_car].team].control == 1) {
                    text_colour = 0xdc;
                }
                sprintf(this_text, s___2d__0071c310, j + 1);
                draw_text(this_text, g, i, 0);
                draw_text(driver_name((int)race_results[j].driver), g + 0x16, i, 0);
                draw_text(&team_names +
                    (unsigned int)teams[race_results[j].team].name *
                    0x14, g + 0x87, i, 0);
                if ((cars[this_car].state == 0x82) ||
                    ((&car_incident)[this_car] != 0)) {
                    retirement_reason((int)(char)(&car_incident)[this_car], this_text);
                }
                else {
                    LoadStringA(app_instance, 0x2333, &text_buffer, 0xff);
                    the_slot10 = &text_buffer;
                    sprintf(this_text, the_slot10);
                }
                draw_text(this_text, g + 0xdf, i, 0);
                sprintf(this_text, &DAT_0071c318, (int)race_results[j].laps);
                draw_text(this_text, (g + 0x12e) - text_width(this_text, 0), i, 0);
            }
        }
    }
}
