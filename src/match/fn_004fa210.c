// MATCH: exact
// Oracle function at virtual address 0x004fa210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"
#include "car.h"
#include "team.h"

extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern char weather_now;
extern char team_names;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_00715080;
extern char s_pit_men_pcx_0071b5dc[];
extern char s_racebutt_edy_0071b5e8[];
extern char s_test_scr_pcx_0071b5cc[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int draw_text();
int draw_bevel(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int load_team_logo(void);
int load_backdrop(char *param_1, unsigned int param_2);
int save_screen(void);
int restore_screen(void);
int load_helmet(unsigned int param_1);
int FUN_004654a0(void);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_004fb150(int param_1);
int FUN_004fb250(int param_1);
int FUN_004fb310(int param_1);
int sprintf();

void draw_testing_page(void)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int x;
        int width;
        char text[200];
        int local8;
    } f;

    if (DAT_00715080 != '_') {
        sprintf(f.text, s_test_scr_pcx_0071b5cc);
        load_backdrop(f.text, 4);
        FUN_004654a0();
        FUN_004a7e80(DAT_0058a600, DAT_0058a5fc, 2, 0x7fff);
        load_backdrop(s_pit_men_pcx_0071b5dc, 0x34);
        f.x = 0x2e;
        text_colour = 10;
        draw_text(&team_names + (unsigned int)teams[DAT_0058a600].name * 0x14, f.x + 2, 0x1ab
            , 9);
        text_colour = 0xe0;
        draw_text(&team_names + (unsigned int)teams[DAT_0058a600].name * 0x14, f.x, 0x1a9
            , 9);
        player_team = (unsigned short)DAT_0058a600;
        load_team_logo();
        text_colour = 0xb;
        LoadStringA(app_instance, 0x2321, &text_buffer, 0xff);
        f.cache1 = (int)&text_buffer;
        f.width = draw_text(f.cache1, f.x, 0x37, 4);
        draw_text(session_track.name, f.width + 7, 0x37, 6);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2720, &text_buffer, 0xff);
        f.cache2 = (int)&text_buffer;
        draw_text(f.cache2, f.x, 0x69, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2721, &text_buffer, 0xff);
        f.cache3 = (int)&text_buffer;
        draw_text(f.cache3, f.x, 0x82, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x3b2d, &text_buffer, 0xff);
        f.cache4 = (int)&text_buffer;
        draw_text(f.cache4, f.x, 0x96, 0);
        save_screen();
        DAT_00715080 = '_';
    }
    else {
        restore_screen();
    }
    load_file_block(s_racebutt_edy_0071b5e8, scratch_buffer, 400, weather_now + 0x4e);
    shade_area(0x262, 0x19, 0x18, 0x18, 0x600);
    draw_bevel(0x262, 0x19, 0x27a, 0x31, 10, 10, 0);
    draw_picture(0, 0x265, 0x1b, 0x14, 0x14, scratch_buffer);
    if (DAT_0058a5fc == -1) {
    }
    else {
        f.local8 = (int)cars[DAT_0058a5f8].driver;
        load_helmet(f.local8);
        draw_picture(0, 0x113, 0x4c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x271f, &text_buffer, 0xff);
        f.cache5 = (int)&text_buffer;
        draw_text(f.cache5, 0x2d, 0x50, 0);
        text_colour = 0xb;
        draw_text(driver_name(f.local8), 0x82, 0x50, 0);
        FUN_004fb150(0);
    }
    FUN_004fb250(0);
    FUN_004fb310(0);
}
