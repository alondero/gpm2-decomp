// MATCH: exact
// Oracle function at virtual address 0x00417c60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char DAT_00715d54;
extern unsigned char DAT_00715d58;
extern unsigned char DAT_00715d5c;
extern unsigned char *country_names;
extern char s__d__d_00715d4c[];
int draw_number(int number, int x, int y, int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(int driver);
int driver_will_not_talk(int team, int driver);
int draw_offered_seat(int flags);
int draw_replaced_driver(int flags);
int draw_negotiation_strip(void);
unsigned int draw_driver_salary(int driver, unsigned int x, unsigned int y, int param_4);
unsigned int driver_has_no_team(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int restore_area(int x, int y, int width, int height);
int draw_money(int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();
int strcpy();

void draw_driver_offer_page(void)
{
    char *this_slot29;
    char *this_slot28;
    char *this_slot27;
    char *this_slot26;
    char *this_slot25;
    char *slot24_2;
    char *slot23_2;
    char *slot22_2;
    char *slot21_2;
    char *slot20_2;
    char *this_slot19;
    char *slot18_2;
    char *slot17_2;
    char *slot16_2;
    char *slot15_2;
    char *slot14_2;
    char *slot13_2;
    char *slot12_2;
    char *slot11_2;
    char *slot10_2;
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
    int k;
    int dead_c994_6;
    unsigned int local_3;
    int local_2;
    int local_1;
    int local_25;
    int the_x;
    int x24_3;
    int local_19;
    int local_18;
    char text_o[80];
    int local_24;
    char this_text[20];
    int x_3;
    unsigned int x_2;

    dead_c994_6 = page_choice_1;
    local_3 = find_driver((int)(short)player_team, page_choice_3) - 1;
    the_x = 0x153;
    x24_3 = 0x24;
    x_2 = 0x1d0;
    if (drivers[page_choice_1].team == player_team) {
        draw_page_background(9);
        the_x = 0x24;
    }
    else {
        draw_page_background(8);
    }
    LoadStringA(app_instance, 0x26aa, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_panel_text(slot0_2, x_2, 0xf4, 0, 0xb);
    if (drivers[page_choice_1].pays_to_drive != 0) {
        LoadStringA(app_instance, 0x276b, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        draw_panel_text(slot1_2, x_2, 0x105, 0, 0xc1);
    }
    else {
        LoadStringA(app_instance, 0x26a9, &text_buffer, 0xff);
        slot2_2 = &text_buffer;
        draw_panel_text(slot2_2, x_2, 0x105, 0, 0xc1);
    }
    LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_panel_text(slot3_2, x_2, 0x11f, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
        slot4_2 = &text_buffer;
        x_3 = draw_panel_text(slot4_2, x_2, 0x138, 0, 0xc1);
        LoadStringA(app_instance, 0x26a7, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        draw_panel_text(slot5_2, x_3 + 2, 0x138, 0, 100);
        LoadStringA(app_instance, 0x26a8, &text_buffer, 0xff);
        slot6_2 = &text_buffer;
        draw_panel_text(slot6_2, x_2, 0x14e, 0, 100);
    }
    draw_negotiation_strip();
    draw_offered_seat(4);
    draw_replaced_driver(4);
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_panel_text(slot7_2, the_x, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x26a3, &text_buffer, 0xff);
    this_slot8 = &text_buffer;
    k = draw_panel_text(this_slot8, the_x, 100, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    slot9_2 = &text_buffer;
    x_3 = draw_panel_text(slot9_2, the_x, 0x73, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    slot10_2 = &text_buffer;
    local_24 = draw_panel_text(slot10_2, the_x, 0x82, 0, 0xc1);
    LoadStringA(app_instance, 0x26a4, &text_buffer, 0xff);
    slot11_2 = &text_buffer;
    local_2 = draw_panel_text(slot11_2, the_x + 0x48, 0x82, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    slot12_2 = &text_buffer;
    local_18 = draw_panel_text(slot12_2, the_x, 0xa1, 0, 0xc1);
    LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
    slot13_2 = &text_buffer;
    local_25 = draw_panel_text(slot13_2, the_x + 0x7e, 0xa1, 0, 0xc1);
    LoadStringA(app_instance, 0x2679, &text_buffer, 0xff);
    slot14_2 = &text_buffer;
    local_19 = draw_panel_text(slot14_2, the_x, 0x91, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
        slot15_2 = &text_buffer;
        local_1 = draw_panel_text(slot15_2, the_x, 0xb4, 0, 0xc1);
        LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
        slot16_2 = &text_buffer;
        draw_panel_text(slot16_2, local_1 + 5, 0xb4, 0, 100);
        LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
        slot17_2 = &text_buffer;
        local_1 = draw_panel_text(slot17_2, local_1 + 5, 0xc4, 0, 100);
    }
    else {
        restore_area(0x216, 0x134, 0x4f, 0x2a);
    }
    text_colour = 0xb;
    draw_number(drivers[page_choice_1].age, local_24 + 5, 0x82, 0);
    draw_text(driver_name(page_choice_1), x_3 + 5, 0x73, 0);
    draw_text((&country_names)[drivers[page_choice_1].country], local_19 + 5, 0x91, 0
        );
    if (drivers[page_choice_1].team == player_team) {
        LoadStringA(app_instance, 0x1920, &text_buffer, 0xff);
        slot18_2 = &text_buffer;
        draw_text(slot18_2, x24_3, 0x51, 6);
    }
    else {
        LoadStringA(app_instance, 0x1920, &text_buffer, 0xff);
        this_slot19 = &text_buffer;
        draw_text(this_slot19, x24_3, 0x51, 6);
        LoadStringA(app_instance, 0x1921, &text_buffer, 0xff);
        slot20_2 = &text_buffer;
        draw_text(slot20_2, the_x, 0x51, 6);
    }
    load_helmet(page_choice_1);
    draw_picture(0, the_x + 0xc9, 0x38, 0x40, 0x40, scratch_buffer);
    draw_driver_salary(page_choice_1, local_18 + 5, 0xa1, 1);
    sprintf(text_o, s__d__d_00715d4c, (unsigned int)drivers[page_choice_1].contract_races_left,
        (unsigned int)drivers[page_choice_1].contract_races);
    draw_text(text_o, local_25 + 5, 0xa1, 0);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        draw_money(&DAT_00715d54, drivers[page_choice_1].race_bonus, local_1 + 5,
            0xb4, 0);
        draw_money(&DAT_00715d58, drivers[page_choice_1].championship_bonus, local_1 + 5,
            0xc4, 0);
    }
    if (driver_has_no_team(page_choice_1) != 0) {
        if (drivers[page_choice_1].age >= 0x15) {
            draw_text(&team_names + 0x104, local_2 + 5, 0x82, 0);
        }
        else {
            LoadStringA(app_instance, 0x2737, &text_buffer, 0xff);
            slot21_2 = &text_buffer;
            draw_text(slot21_2, local_2 + 5, 0x82, 0);
        }
    }
    else {
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name * 0x14,
            local_2 + 5, 0x82, 0);
    }
    switch (page_choice_3) {
    case 0:
        LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
        slot22_2 = &text_buffer;
        strcpy(this_text, slot22_2);
        break;
    case 1:
        LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
        slot23_2 = &text_buffer;
        strcpy(this_text, slot23_2);
        break;
    case 2:
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        slot24_2 = &text_buffer;
        strcpy(this_text, slot24_2);
        break;
    }
    if (drivers[page_choice_1].team != player_team) {
        k = draw_text(this_text, k + 4, 100, 0) + 4;
    }
    if ((char)drivers[page_choice_1].absence_races != 0) {
        k = draw_text(&DAT_00715d5c, k, 100, 0) + 4;
        if (drivers[page_choice_1].absence_cause == 0) {
            LoadStringA(app_instance, 0x23b3, &text_buffer, 0xff);
            this_slot25 = &text_buffer;
            draw_text(this_slot25, k, 100, 0);
        }
        else {
            LoadStringA(app_instance, 0x235e, &text_buffer, 0xff);
            this_slot26 = &text_buffer;
            draw_text(this_slot26, k, 100, 0);
        }
    }
    if (driver_will_not_talk((int)(short)player_team, page_choice_1) != 0) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1969, &text_buffer, 0xff);
        this_slot27 = &text_buffer;
        x_3 = draw_text(this_slot27, 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(driver_name(page_choice_1), x_3 + 4, 0xf4, 0);
    }
    else {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x143, &text_buffer, 0xff);
        this_slot28 = &text_buffer;
        draw_text(this_slot28, 0x41, 0xf4, 0);
        LoadStringA(app_instance, 0x144, &text_buffer, 0xff);
        this_slot29 = &text_buffer;
        draw_text(this_slot29, 0x41, 0x103, 0);
    }
}
