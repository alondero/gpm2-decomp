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
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int load_helmet(unsigned int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004174c0(int param_1)
{
    struct {
        int c_f8;
        int c_f4;
        int c_f0;
        int c_ec;
        int c_e8;
        int c_e4;
        int c_e0;
        int c_dc;
        int c_d8;
        int c_d4;
        int c_d0;
        int c_cc;
        int c_c8;
        int c_c4;
        int c_c0;
        int driver;
        int width_b8;
        int width_b4;
        int x;
        int width_ac;
        int width_a8;
        char text[148];
        int pad10;
        int width_c;
        int width_8;
        int width_4;
    } frame;

    frame.driver = find_driver((int)(short)player_team, page_choice_3) - 1;
    frame.x = 0x24;
    if (drivers[page_choice_1].team == player_team) {
    }
    else {
        text_colour = 0xb;
        restore_area(0x154, 0x5f, 0xfa, 0x8c);
        restore_area(0x1fe, 0xaf, 0x46, 0x2d);
        LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
        frame.c_c0 = &text_buffer;
        draw_panel_text(frame.c_c0, frame.x, 0x3c, 4, 0xb);
        LoadStringA(app_instance, 0x26a6, &text_buffer, 0xff);
        frame.c_c4 = &text_buffer;
        frame.width_b8 = draw_panel_text(frame.c_c4, frame.x, 100, 0, 0xc1);
        LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
        frame.c_c8 = &text_buffer;
        frame.width_4 = draw_panel_text(frame.c_c8, frame.x, 0x73, 0, 0xc1);
        LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
        frame.c_cc = &text_buffer;
        frame.width_8 = draw_panel_text(frame.c_cc, frame.x, 0x83, 0, 0xc1);
        LoadStringA(app_instance, 0x268f, &text_buffer, 0xff);
        frame.c_d0 = &text_buffer;
        frame.width_c = draw_panel_text(frame.c_d0, frame.x, 0xa1, 0, 0xc1);
        LoadStringA(app_instance, 0x26a5, &text_buffer, 0xff);
        frame.c_d4 = &text_buffer;
        frame.width_ac = draw_panel_text(frame.c_d4, frame.x + 0x78, 0xa1, 0, 0xc1);
        LoadStringA(app_instance, 0x2679, &text_buffer, 0xff);
        frame.c_d8 = &text_buffer;
        frame.width_a8 = draw_panel_text(frame.c_d8, frame.x, 0x91, 0, 0xc1);
        if (drivers[page_choice_1].pays_to_drive == 0) {
            LoadStringA(app_instance, 0x2691, &text_buffer, 0xff);
            frame.c_dc = &text_buffer;
            frame.width_b4 = draw_panel_text(frame.c_dc, frame.x, 0xb4, 0, 0xc1);
            LoadStringA(app_instance, 0x2692, &text_buffer, 0xff);
            frame.c_e0 = &text_buffer;
            draw_panel_text(frame.c_e0, frame.width_b4 + 5, 0xb4, 0, 100);
            LoadStringA(app_instance, 0x2693, &text_buffer, 0xff);
            frame.c_e4 = &text_buffer;
            frame.width_b4 = draw_panel_text(frame.c_e4, frame.width_b4 + 5, 0xc4, 0, 100);
        }
        text_colour = 0xb;
        if (frame.driver < 0) {
            LoadStringA(app_instance, 0x141, &text_buffer, 0xff);
            frame.c_e8 = &text_buffer;
            draw_text(frame.c_e8, frame.width_4 + 5, 0x73, 0);
            LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
            frame.c_ec = &text_buffer;
            draw_text(frame.c_ec, frame.width_b8 + 5, 100, 0);
        }
        else {
            sprintf(frame.text, s__d__d_00715d38, (unsigned int)drivers[frame.driver].contract_races_left,
                (unsigned int)drivers[frame.driver].contract_races);
            draw_text(frame.text, frame.width_ac + 5, 0xa1, 0);
            if (drivers[page_choice_1].pays_to_drive == 0) {
                draw_money(&DAT_00715d40, drivers[frame.driver].race_bonus, frame.width_b4 + 5, 0xb4, 0
                    );
                draw_money(&DAT_00715d44, drivers[frame.driver].championship_bonus, frame.width_b4 + 5, 0xc4, 0
                    );
            }
            draw_money(&DAT_00715d48, drivers[frame.driver].salary, frame.width_c + 5, 0xa1, 0);
            draw_number(drivers[frame.driver].age, frame.width_8 + 5, 0x83, 0);
            draw_text(driver_name(frame.driver), frame.width_4 + 5, 0x73, 0);
            draw_text((&country_names)[drivers[frame.driver].country], frame.width_a8 + 5, 0x91, 0);
            if (drivers[frame.driver].seat == 0) {
                LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
                frame.c_f0 = &text_buffer;
                draw_text(frame.c_f0, frame.width_b8 + 5, 100, 0);
            }
            else if (drivers[frame.driver].seat == 1) {
                LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
                frame.c_f4 = &text_buffer;
                draw_text(frame.c_f4, frame.width_b8 + 5, 100, 0);
            }
            else {
                LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
                frame.c_f8 = &text_buffer;
                draw_text(frame.c_f8, frame.width_b8 + 5, 100, 0);
            }
            load_helmet(frame.driver);
            draw_picture(0, 0xed, 0x38, 0x40, 0x40, scratch_buffer);
        }
        if ((param_1 & 4) == 0) {
            refresh_area(0x154, 0x37, 0x118, 0xe1);
        }
    }
}
