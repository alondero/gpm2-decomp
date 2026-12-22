// MATCH: exact
// Oracle function at virtual address 0x00451a80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "team.h"

extern int page_choice_2;
extern unsigned char races_in_season;
extern char team_names;
extern char engine_names;
extern short race_index;
extern char manufacturer_names;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int DAT_006e8b04;
extern int app_instance;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern char s________0071764c[];
extern char s_compicon_edy_00717654[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004432a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00452350(unsigned int param_1);
char * trim_name(char *param_1, char *param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00451a80(int param_1)
{
    struct {
        int tempy;
        int cache;
        int value;
        int driverloop;
        char bitmap[1024];
        int coord;
        int x;
        int icons;
        char filename[152];
        int count;
    } frame;

    frame.icons = 0;
    text_colour = 0xb;
    frame.x = 0x7e;
    FUN_004433b0(&engine_names + engines[DAT_006e8b04].name * 0x14, frame.x, 0x69, 0x46, 0);
    frame.coord = draw_number((int)engines[DAT_006e8b04].weight, frame.x, 0xa5, 0);
    LoadStringA(app_instance, 0x23af, &text_buffer, 0xff);
    frame.cache = (int)&text_buffer;
    draw_text(frame.cache, frame.coord + 3, 0xa5, 0);
    draw_number((int)engines[DAT_006e8b04].horsepower, frame.x, 0x91, 0);
    FUN_004433b0(&manufacturer_names + engines[DAT_006e8b04].manufacturer * 0x14, frame.x, 0x7d, 100, 0
        );
    FUN_004432a0((int)engines[DAT_006e8b04].age, frame.x, 0xb9, 0x28, 0);
    frame.count = 0;
    for (frame.driverloop = 0; frame.driverloop < 0xd; frame.driverloop = frame.driverloop + 1) {
        if ((teams[frame.driverloop].engine == DAT_006e8b04) &&
            (teams[frame.driverloop].control != 2)) {
            if (frame.driverloop != ((&page_choice_2)[0] + 0)) {
                frame.count = frame.count + 1;
                frame.tempy = frame.icons;
                frame.icons = frame.icons + 1;
                FUN_004433b0(&team_names + (unsigned int)teams[frame.driverloop].name * 0x14, 0x11d,
                    frame.tempy * 0xf + 0x69, 100, 0);
            }
        }
    }
    if (frame.count == 0) {
        FUN_004433b0(s________0071764c, 0x11d, 0x69, 100, 0);
    }
    draw_text((&PTR_s_xxxxxxxxxx_00716050)[(char)engines[DAT_006e8b04].quality], 0xfa, 0xb9, 0)
        ;
    frame.coord = 0xaa;
    trim_name(&manufacturer_names + engines[DAT_006e8b04].manufacturer * 0x14, frame.filename);
    if (0 <= page_choice_2) {
        load_file_block(s_compicon_edy_00717654, frame.bitmap, 0x400,
            teams[page_choice_2].logo);
        if (teams[page_choice_2].control != 2) {
            text_colour = 10;
            text_colour = 0xe0;
        }
        if (FUN_00452350(teams[page_choice_2].engine) != 0) {
            trim_name(&manufacturer_names +
                engines[(unsigned int)teams[page_choice_2].engine].manufacturer *
                0x14, frame.filename);
        }
    }
    restore_area(0x1e, 0x148, 200, 0x3c);
    if (teams[player_team].engine == DAT_006e8b04) {
        frame.value = (unsigned int)races_in_season - (int)race_index;
        if ((unsigned int)teams[player_team].engine ==
            (unsigned int)teams[player_team].engine_races_left) {
            if (teams[player_team].engine_races_left != 16) {
                frame.value = frame.value + (teams[player_team].engine_seasons - 1) * 0x10;
            }
        }
        if (teams[player_team].engine_seasons == 0) {
            FUN_004f05b0(0xffffffff,
                &manufacturer_names + (unsigned int)teams[player_team].engine * 0x14,
                frame.value);
        }
        else {
            FUN_004f05b0(0, &manufacturer_names + (unsigned int)teams[player_team].engine * 0x14,
                frame.value);
        }
        show_area(0x1e, 0x148, 200, 0x3c);
    }
    if (param_1 != 0) {
        show_area(0x9b, 0x50, 0xfa, 300);
    }
}
