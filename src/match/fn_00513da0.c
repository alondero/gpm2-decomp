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
extern char team_logo;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char page_background;
extern char DAT_0071bf88;
extern char s_pit_men_pcx_0071bf7c[];
extern char s_pit_scr_pcx_0071bf70[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_team_logo(void);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int restore_screen(void);
int load_helmet(unsigned int driver);
int draw_team_car(int team, int seat, int place, unsigned int flags);
int draw_laps_to_stop(int redraw);
int draw_driver_comments(int redraw);
int draw_empty_pit_laps(int draw);
int draw_tyre_sets(int redraw);
int car_number(int car);
int sprintf();

void draw_pit_stops_page(void)
{
    int the_c_a4;
    int c_a0_4;
    int the_c_9c;
    int c_98;
    int c_94;
    int c_4;
    int c_8c_6;
    int c_88;
    int c;
    int the_c;
    int the_c_7c;
    int dead78_8;
    int dead74_8;
    int width_9;
    int p;
    char text_9[100];
    int driver_a;

    dead74_8 = 0;
    dead78_8 = 0;
    p = 0x28;
    if (page_background != '_') {
        sprintf(text_9, s_pit_scr_pcx_0071bf70);
        load_backdrop(text_9, 4);
        save_screen();
        page_background = '_';
    }
    else {
        restore_screen();
    }
    draw_team_car(page_choice_1, page_choice_2, 2, 0x7fff);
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
    draw_picture(0, 600, 7, 0x20, 0x20, &team_logo);
    text_colour = 0xdc;
    p = 0x3d;
    driver_a = (int)cars[page_choice_3].driver;
    sprintf(text_9, &DAT_0071bf88, car_number(page_choice_3));
    width_9 = draw_text(text_9, 0x33, p, 0);
    if (0x5f < driver_a) {
        driver_a = 0;
    }
    load_helmet(driver_a);
    draw_picture(0, 0x113, 0x28, 0x40, 0x40, scratch_buffer);
    text_colour = 0xb;
    width_9 = draw_text(driver_name(driver_a), width_9, p, 0);
    LoadStringA(app_instance, 0x25ea, &text_buffer, 0xff);
    the_c_7c = (int)&text_buffer;
    draw_text((char *)the_c_7c, 0x33, 0x29, 4);
    if (cars[page_choice_3].status >= 8) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x2407, &text_buffer, 0xff);
        the_c = (int)&text_buffer;
        draw_text((char *)the_c, 0x34, 0x88, 0);
    }
    else {
        p = 0x4e;
        text_colour = 100;
        LoadStringA(app_instance, 0x23ab, &text_buffer, 0xff);
        c = (int)&text_buffer;
        width_9 = draw_text((char *)c, 0xc1, p, 0);
        if (cars[page_choice_3].lap_target <
            (short)(unsigned short)cars[page_choice_3].lap) {
            cars[page_choice_3].lap =
                *(unsigned char *)(page_choice_3 * 0x606 + 0x1e + DAT_00638ba8);
        }
        text_colour = 0xb;
        draw_number(cars[page_choice_3].lap, 0xfb, p, 0);
        p = p + 0x12;
        text_colour = 100;
        LoadStringA(app_instance, 0x1c9f, &text_buffer, 0xff);
        c_88 = (int)&text_buffer;
        width_9 = draw_text((char *)c_88, 0xc1, p, 0);
        text_colour = 0xb;
        draw_number((int)cars[page_choice_3].lap_target, 0xfb, p, 0);
        LoadStringA(app_instance, 0x277c, &text_buffer, 0xff);
        c_8c_6 = (int)&text_buffer;
        width_9 = draw_text((char *)c_8c_6, 0x33, 0x5a, 0);
        text_colour = 100;
        LoadStringA(app_instance, 0x25eb, &text_buffer, 0xff);
        c_4 = (int)&text_buffer;
        width_9 = draw_text((char *)c_4, 0xc1, 0x72, 0);
        draw_laps_to_stop(0);
        text_colour = 0xdc;
        p = 0xca;
        LoadStringA(app_instance, 0x25ec, &text_buffer, 0xff);
        c_94 = (int)&text_buffer;
        draw_text((char *)c_94, 0x33, p, 0);
        LoadStringA(app_instance, 0x1c99, &text_buffer, 0xff);
        c_98 = (int)&text_buffer;
        draw_centred_text((char *)c_98, 0xb4, p, 0);
        LoadStringA(app_instance, 0x1c9a, &text_buffer, 0xff);
        the_c_9c = (int)&text_buffer;
        draw_centred_text((char *)the_c_9c, 0xfa, p, 0);
        LoadStringA(app_instance, 0x1c9b, &text_buffer, 0xff);
        c_a0_4 = (int)&text_buffer;
        draw_centred_text((char *)c_a0_4, 0x139, p, 0);
        draw_tyre_sets(0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1c9d, &text_buffer, 0xff);
        the_c_a4 = (int)&text_buffer;
        draw_text((char *)the_c_a4, 0x33, 0x97, 0);
        draw_driver_comments(0);
        draw_empty_pit_laps(0);
    }
}
