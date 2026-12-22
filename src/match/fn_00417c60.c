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
int draw_number(int a1, int a2, int a3, int a4);
int draw_text();
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int load_helmet(int param_1);
int FUN_00417310(int param_1, int param_2);
int FUN_00417370(int param_1);
int FUN_004174c0(int param_1);
int FUN_00429f90(void);
unsigned int FUN_0042ace0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
unsigned int FUN_0042b2c0(unsigned int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int restore_area(int p1, int row, int width, int height);
int draw_money(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void draw_driver_offer_page(void)
{
    struct {
        char *slot29;
        char *slot28;
        char *slot27;
        char *slot26;
        char *slot25;
        char *slot24;
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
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
        int local_9c;
        int dead_c994;
        unsigned int uVar6;
        int iVar1;
        int iVar5;
        int iVar3;
        int local_84;
        int x24;
        int iVar4;
        int iVar2;
        char local_74[80];
        int local_24;
        char local_20[20];
        int local_c;
        unsigned int local_8;
    } frame;

    frame.dead_c994 = page_choice_1;
    frame.uVar6 = find_driver((int)(short)player_team, page_choice_3) - 1;
    frame.local_84 = 0x153;
    frame.x24 = 0x24;
    frame.local_8 = 0x1d0;
    if (drivers[page_choice_1].team == player_team) {
        draw_page_background(9);
        frame.local_84 = 0x24;
    }
    else {
        draw_page_background(8);
    }
    LoadStringA(app_instance, 0x26aa, &text_buffer, 0xff);
    frame.slot0 = &text_buffer;
    draw_panel_text(frame.slot0, frame.local_8, 0xf4, 0, 0xb);
    if (drivers[page_choice_1].pays_to_drive != 0) {
        LoadStringA(app_instance, 0x276b, &text_buffer, 0xff);
        frame.slot1 = &text_buffer;
        draw_panel_text(frame.slot1, frame.local_8, 0x105, 0, 0xc1);
    }
    else {
        LoadStringA(app_instance, 0x26a9, &text_buffer, 0xff);
        frame.slot2 = &text_buffer;
        draw_panel_text(frame.slot2, frame.local_8, 0x105, 0, 0xc1);
    }
    LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
    frame.slot3 = &text_buffer;
    draw_panel_text(frame.slot3, frame.local_8, 0x11f, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
        frame.slot4 = &text_buffer;
        frame.local_c = draw_panel_text(frame.slot4, frame.local_8, 0x138, 0, 0xc1);
        LoadStringA(app_instance, 0x26a7, &text_buffer, 0xff);
        frame.slot5 = &text_buffer;
        draw_panel_text(frame.slot5, frame.local_c + 2, 0x138, 0, 100);
        LoadStringA(app_instance, 0x26a8, &text_buffer, 0xff);
        frame.slot6 = &text_buffer;
        draw_panel_text(frame.slot6, frame.local_8, 0x14e, 0, 100);
    }
    FUN_00429f90();
    FUN_00417370(4);
    FUN_004174c0(4);
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    frame.slot7 = &text_buffer;
    draw_panel_text(frame.slot7, frame.local_84, 0x3c, 4, 0xb);
    LoadStringA(app_instance, 0x26a3, &text_buffer, 0xff);
    frame.slot8 = &text_buffer;
    frame.local_9c = draw_panel_text(frame.slot8, frame.local_84, 100, 0, 0xc1);
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    frame.slot9 = &text_buffer;
    frame.local_c = draw_panel_text(frame.slot9, frame.local_84, 0x73, 0, 0xc1);
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    frame.slot10 = &text_buffer;
    frame.local_24 = draw_panel_text(frame.slot10, frame.local_84, 0x82, 0, 0xc1);
    LoadStringA(app_instance, 0x26a4, &text_buffer, 0xff);
    frame.slot11 = &text_buffer;
    frame.iVar1 = draw_panel_text(frame.slot11, frame.local_84 + 0x48, 0x82, 0, 0xc1);
    LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
    frame.slot12 = &text_buffer;
    frame.iVar2 = draw_panel_text(frame.slot12, frame.local_84, 0xa1, 0, 0xc1);
    LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
    frame.slot13 = &text_buffer;
    frame.iVar3 = draw_panel_text(frame.slot13, frame.local_84 + 0x7e, 0xa1, 0, 0xc1);
    LoadStringA(app_instance, 0x2679, &text_buffer, 0xff);
    frame.slot14 = &text_buffer;
    frame.iVar4 = draw_panel_text(frame.slot14, frame.local_84, 0x91, 0, 0xc1);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
        frame.slot15 = &text_buffer;
        frame.iVar5 = draw_panel_text(frame.slot15, frame.local_84, 0xb4, 0, 0xc1);
        LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
        frame.slot16 = &text_buffer;
        draw_panel_text(frame.slot16, frame.iVar5 + 5, 0xb4, 0, 100);
        LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
        frame.slot17 = &text_buffer;
        frame.iVar5 = draw_panel_text(frame.slot17, frame.iVar5 + 5, 0xc4, 0, 100);
    }
    else {
        restore_area(0x216, 0x134, 0x4f, 0x2a);
    }
    text_colour = 0xb;
    draw_number(drivers[page_choice_1].age, frame.local_24 + 5, 0x82, 0);
    draw_text(driver_name(page_choice_1), frame.local_c + 5, 0x73, 0);
    draw_text((&country_names)[drivers[page_choice_1].country], frame.iVar4 + 5, 0x91, 0
        );
    if (drivers[page_choice_1].team == player_team) {
        LoadStringA(app_instance, 0x1920, &text_buffer, 0xff);
        frame.slot18 = &text_buffer;
        draw_text(frame.slot18, frame.x24, 0x51, 6);
    }
    else {
        LoadStringA(app_instance, 0x1920, &text_buffer, 0xff);
        frame.slot19 = &text_buffer;
        draw_text(frame.slot19, frame.x24, 0x51, 6);
        LoadStringA(app_instance, 0x1921, &text_buffer, 0xff);
        frame.slot20 = &text_buffer;
        draw_text(frame.slot20, frame.local_84, 0x51, 6);
    }
    load_helmet(page_choice_1);
    draw_picture(0, frame.local_84 + 0xc9, 0x38, 0x40, 0x40, scratch_buffer);
    FUN_0042ace0(page_choice_1, frame.iVar2 + 5, 0xa1, 1);
    sprintf(frame.local_74, s__d__d_00715d4c, (unsigned int)drivers[page_choice_1].contract_races_left,
        (unsigned int)drivers[page_choice_1].contract_races);
    draw_text(frame.local_74, frame.iVar3 + 5, 0xa1, 0);
    if (drivers[page_choice_1].pays_to_drive == 0) {
        draw_money(&DAT_00715d54, drivers[page_choice_1].race_bonus, frame.iVar5 + 5,
            0xb4, 0);
        draw_money(&DAT_00715d58, drivers[page_choice_1].championship_bonus, frame.iVar5 + 5,
            0xc4, 0);
    }
    if (FUN_0042b2c0(page_choice_1) != 0) {
        if (drivers[page_choice_1].age >= 0x15) {
            draw_text(&team_names + 0x104, frame.iVar1 + 5, 0x82, 0);
        }
        else {
            LoadStringA(app_instance, 0x2737, &text_buffer, 0xff);
            frame.slot21 = &text_buffer;
            draw_text(frame.slot21, frame.iVar1 + 5, 0x82, 0);
        }
    }
    else {
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[page_choice_1].team].name * 0x14,
            frame.iVar1 + 5, 0x82, 0);
    }
    switch (page_choice_3) {
    case 0:
        LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
        frame.slot22 = &text_buffer;
        strcpy(frame.local_20, frame.slot22);
        break;
    case 1:
        LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
        frame.slot23 = &text_buffer;
        strcpy(frame.local_20, frame.slot23);
        break;
    case 2:
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        frame.slot24 = &text_buffer;
        strcpy(frame.local_20, frame.slot24);
        break;
    }
    if (drivers[page_choice_1].team != player_team) {
        frame.local_9c = draw_text(frame.local_20, frame.local_9c + 4, 100, 0) + 4;
    }
    if ((char)drivers[page_choice_1].absence_races != 0) {
        frame.local_9c = draw_text(&DAT_00715d5c, frame.local_9c, 100, 0) + 4;
        if (drivers[page_choice_1].absence_cause == 0) {
            LoadStringA(app_instance, 0x23b3, &text_buffer, 0xff);
            frame.slot25 = &text_buffer;
            draw_text(frame.slot25, frame.local_9c, 100, 0);
        }
        else {
            LoadStringA(app_instance, 0x235e, &text_buffer, 0xff);
            frame.slot26 = &text_buffer;
            draw_text(frame.slot26, frame.local_9c, 100, 0);
        }
    }
    if (FUN_00417310((int)(short)player_team, page_choice_1) != 0) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1969, &text_buffer, 0xff);
        frame.slot27 = &text_buffer;
        frame.local_c = draw_text(frame.slot27, 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(driver_name(page_choice_1), frame.local_c + 4, 0xf4, 0);
    }
    else {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x143, &text_buffer, 0xff);
        frame.slot28 = &text_buffer;
        draw_text(frame.slot28, 0x41, 0xf4, 0);
        LoadStringA(app_instance, 0x144, &text_buffer, 0xff);
        frame.slot29 = &text_buffer;
        draw_text(frame.slot29, 0x41, 0x103, 0);
    }
}
