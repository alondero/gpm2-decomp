// MATCH: exact
// Oracle function at virtual address 0x004174c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char DAT_00715d40;
extern unsigned char DAT_00715d44;
extern unsigned char DAT_00715d48;
extern unsigned char *country_names;
extern char s__d__d_00715d38[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_helmet(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_replaced_driver(int flags)
{
    int c_f8_4;
    int c_f4_4;
    int the_c_f0;
    int c_ec_3;
    int c_e8_4;
    int the_c_e4;
    int c_e0_5;
    int c_dc_3;
    int the_c_d8;
    int c_d4_4;
    int this_c_d0;
    int c_cc_2;
    int c_c8_4;
    int this_c_c4;
    int c_c0_4;
    int driver_j;
    int width_b8_7;
    int width_b4_7;
    int i;
    int width_ac_6;
    int width_a8_7;
    char the_text[148];
    int unused_3;
    int width_c_4;
    int width_2;
    int the_width;

    driver_j = find_driver((int)(short)player_team, page_choice_3) - 1;
    i = 0x24;
    if (drivers[page_choice_1].team == player_team) {
    }
    else {
        text_colour = 0xb;
        restore_area(0x154, 0x5f, 0xfa, 0x8c);
        restore_area(0x1fe, 0xaf, 0x46, 0x2d);
        LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
        c_c0_4 = &text_buffer;
        draw_panel_text(c_c0_4, i, 0x3c, 4, 0xb);
        LoadStringA(app_instance, 0x26a6, &text_buffer, 0xff);
        this_c_c4 = &text_buffer;
        width_b8_7 = draw_panel_text(this_c_c4, i, 100, 0, 0xc1);
        LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
        c_c8_4 = &text_buffer;
        the_width = draw_panel_text(c_c8_4, i, 0x73, 0, 0xc1);
        LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
        c_cc_2 = &text_buffer;
        width_2 = draw_panel_text(c_cc_2, i, 0x83, 0, 0xc1);
        LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
        this_c_d0 = &text_buffer;
        width_c_4 = draw_panel_text(this_c_d0, i, 0xa1, 0, 0xc1);
        LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
        c_d4_4 = &text_buffer;
        width_ac_6 = draw_panel_text(c_d4_4, i + 0x78, 0xa1, 0, 0xc1);
        LoadStringA(app_instance, 0x2679, &text_buffer, 0xff);
        the_c_d8 = &text_buffer;
        width_a8_7 = draw_panel_text(the_c_d8, i, 0x91, 0, 0xc1);
        if (drivers[page_choice_1].pays_to_drive == 0) {
            LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
            c_dc_3 = &text_buffer;
            width_b4_7 = draw_panel_text(c_dc_3, i, 0xb4, 0, 0xc1);
            LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
            c_e0_5 = &text_buffer;
            draw_panel_text(c_e0_5, width_b4_7 + 5, 0xb4, 0, 100);
            LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
            the_c_e4 = &text_buffer;
            width_b4_7 = draw_panel_text(the_c_e4, width_b4_7 + 5, 0xc4, 0, 100);
        }
        text_colour = 0xb;
        if (driver_j < 0) {
            LoadStringA(app_instance, 0x141, &text_buffer, 0xff);
            c_e8_4 = &text_buffer;
            draw_text(c_e8_4, the_width + 5, 0x73, 0);
            LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
            c_ec_3 = &text_buffer;
            draw_text(c_ec_3, width_b8_7 + 5, 100, 0);
        }
        else {
            sprintf(the_text, s__d__d_00715d38, (unsigned int)drivers[driver_j].contract_races_left,
                (unsigned int)drivers[driver_j].contract_races);
            draw_text(the_text, width_ac_6 + 5, 0xa1, 0);
            if (drivers[page_choice_1].pays_to_drive == 0) {
                draw_money(&DAT_00715d40, drivers[driver_j].race_bonus, width_b4_7 + 5, 0xb4, 0
                    );
                draw_money(&DAT_00715d44, drivers[driver_j].championship_bonus, width_b4_7 + 5, 0xc4, 0
                    );
            }
            draw_money(&DAT_00715d48, drivers[driver_j].salary, width_c_4 + 5, 0xa1, 0);
            draw_number(drivers[driver_j].age, width_2 + 5, 0x83, 0);
            draw_text(driver_name(driver_j), the_width + 5, 0x73, 0);
            draw_text((&country_names)[drivers[driver_j].country], width_a8_7 + 5, 0x91, 0);
            if (drivers[driver_j].seat == 0) {
                LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
                the_c_f0 = &text_buffer;
                draw_text(the_c_f0, width_b8_7 + 5, 100, 0);
            }
            else if (drivers[driver_j].seat == 1) {
                LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
                c_f4_4 = &text_buffer;
                draw_text(c_f4_4, width_b8_7 + 5, 100, 0);
            }
            else {
                LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
                c_f8_4 = &text_buffer;
                draw_text(c_f8_4, width_b8_7 + 5, 100, 0);
            }
            load_helmet(driver_j);
            draw_picture(0, 0xed, 0x38, 0x40, 0x40, scratch_buffer);
        }
        if ((flags & 4) == 0) {
            refresh_area(0x154, 0x37, 0x118, 0xe1);
        }
    }
}
