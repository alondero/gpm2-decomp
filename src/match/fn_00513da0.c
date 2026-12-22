// MATCH: exact
// Oracle function at virtual address 0x00513da0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"
#include "team.h"

extern int DAT_00638ba8;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char team_names;
extern char text_buffer;
extern char DAT_006daf00;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_00715080;
extern char DAT_0071bf88;
extern char s_pit_men_pcx_0071bf7c[];
extern char s_pit_scr_pcx_0071bf70[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int text_width(int param_1, unsigned int param_2);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int load_team_logo(void);
int load_backdrop(char *param_1, unsigned int param_2);
int save_screen(void);
int restore_screen(void);
int load_helmet(unsigned int param_1);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_005144a0(int param_1);
int FUN_005146b0(int param_1);
int FUN_00514a50(int param_1);
int FUN_00514b30(int param_1);
int car_number(int param_1);
int sprintf();

void draw_pit_stops_page(void)
{
    struct {
        int c_a4;
        int c_a0;
        int c_9c;
        int c_98;
        int c_94;
        int c_90;
        int c_8c;
        int c_88;
        int c_84;
        int c_80;
        int c_7c;
        int dead78;
        int dead74;
        int width;
        int y;
        char text[100];
        int driver;
    } frame;

    frame.dead74 = 0;
    frame.dead78 = 0;
    frame.y = 0x28;
    if (DAT_00715080 != '_') {
        sprintf(frame.text, s_pit_scr_pcx_0071bf70);
        load_backdrop(frame.text, 4);
        save_screen();
        DAT_00715080 = '_';
    }
    else {
        restore_screen();
    }
    FUN_004a7e80(page_choice_1, page_choice_2, 2, 0x7fff);
    load_backdrop(s_pit_men_pcx_0071bf7c, 0x34);
    text_colour = 10;
    draw_text(&team_names + (unsigned int)teams[page_choice_1].name * 0x14,
        0x250 - text_width(&team_names + (unsigned int)teams[page_choice_1].name * 0x14, 9),
        0xe, 9);
    text_colour = 0xe0;
    draw_text(&team_names + (unsigned int)teams[page_choice_1].name * 0x14,
        0x24e - text_width(&team_names + (unsigned int)teams[page_choice_1].name * 0x14, 9),
        0xc, 9);
    player_team = (unsigned short)page_choice_1;
    load_team_logo();
    draw_picture(0, 600, 7, 0x20, 0x20, &DAT_006daf00);
    text_colour = 0xdc;
    frame.y = 0x3d;
    frame.driver = (int)cars[page_choice_3].driver;
    sprintf(frame.text, &DAT_0071bf88, car_number(page_choice_3));
    frame.width = draw_text(frame.text, 0x33, frame.y, 0);
    if (0x5f < frame.driver) {
        frame.driver = 0;
    }
    load_helmet(frame.driver);
    draw_picture(0, 0x113, 0x28, 0x40, 0x40, scratch_buffer);
    text_colour = 0xb;
    frame.width = draw_text(driver_name(frame.driver), frame.width, frame.y, 0);
    LoadStringA(app_instance, 0x25ea, &text_buffer, 0xff);
    frame.c_7c = (int)&text_buffer;
    draw_text((char *)frame.c_7c, 0x33, 0x29, 4);
    if (cars[page_choice_3].status >= 8) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x2407, &text_buffer, 0xff);
        frame.c_80 = (int)&text_buffer;
        draw_text((char *)frame.c_80, 0x34, 0x88, 0);
    }
    else {
        frame.y = 0x4e;
        text_colour = 100;
        LoadStringA(app_instance, 0x23ab, &text_buffer, 0xff);
        frame.c_84 = (int)&text_buffer;
        frame.width = draw_text((char *)frame.c_84, 0xc1, frame.y, 0);
        if (cars[page_choice_3].lap_target <
            (short)(unsigned short)cars[page_choice_3].lap) {
            cars[page_choice_3].lap =
                *(unsigned char *)(page_choice_3 * 0x606 + 0x1e + DAT_00638ba8);
        }
        text_colour = 0xb;
        draw_number(cars[page_choice_3].lap, 0xfb, frame.y, 0);
        frame.y = frame.y + 0x12;
        text_colour = 100;
        LoadStringA(app_instance, 0x1c9f, &text_buffer, 0xff);
        frame.c_88 = (int)&text_buffer;
        frame.width = draw_text((char *)frame.c_88, 0xc1, frame.y, 0);
        text_colour = 0xb;
        draw_number((int)cars[page_choice_3].lap_target, 0xfb, frame.y, 0);
        LoadStringA(app_instance, 0x277c, &text_buffer, 0xff);
        frame.c_8c = (int)&text_buffer;
        frame.width = draw_text((char *)frame.c_8c, 0x33, 0x5a, 0);
        text_colour = 100;
        LoadStringA(app_instance, 0x25eb, &text_buffer, 0xff);
        frame.c_90 = (int)&text_buffer;
        frame.width = draw_text((char *)frame.c_90, 0xc1, 0x72, 0);
        FUN_005144a0(0);
        text_colour = 0xdc;
        frame.y = 0xca;
        LoadStringA(app_instance, 0x25ec, &text_buffer, 0xff);
        frame.c_94 = (int)&text_buffer;
        draw_text((char *)frame.c_94, 0x33, frame.y, 0);
        LoadStringA(app_instance, 0x1c99, &text_buffer, 0xff);
        frame.c_98 = (int)&text_buffer;
        draw_centred_text((char *)frame.c_98, 0xb4, frame.y, 0);
        LoadStringA(app_instance, 0x1c9a, &text_buffer, 0xff);
        frame.c_9c = (int)&text_buffer;
        draw_centred_text((char *)frame.c_9c, 0xfa, frame.y, 0);
        LoadStringA(app_instance, 0x1c9b, &text_buffer, 0xff);
        frame.c_a0 = (int)&text_buffer;
        draw_centred_text((char *)frame.c_a0, 0x139, frame.y, 0);
        FUN_00514b30(0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1c9d, &text_buffer, 0xff);
        frame.c_a4 = (int)&text_buffer;
        draw_text((char *)frame.c_a4, 0x33, 0x97, 0);
        FUN_005146b0(0);
        FUN_00514a50(0);
    }
}
