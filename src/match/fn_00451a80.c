// MATCH: exact
// Oracle function at virtual address 0x00451a80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_0069c998;
extern unsigned char races_in_season;
extern char DAT_0069def0;
extern char DAT_0069def2;
extern char DAT_0069def4;
extern char DAT_0069defc;
extern char DAT_0069defd;
extern char DAT_0069df01;
extern char team_names;
extern char engine_names;
extern short race_index;
extern char DAT_006b60d0;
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
    FUN_004433b0(&engine_names + (char)(&DAT_0069def0)[DAT_006e8b04 * 0x20] * 0x14, frame.x, 0x69, 0x46, 0);
    frame.coord = draw_number((int)*(short *)(&DAT_0069def4 + DAT_006e8b04 * 0x20), frame.x, 0xa5, 0);
    LoadStringA(app_instance, 0x23af, &text_buffer, 0xff);
    frame.cache = (int)&text_buffer;
    draw_text(frame.cache, frame.coord + 3, 0xa5, 0);
    draw_number((int)*(short *)(&DAT_0069def2 + DAT_006e8b04 * 0x20), frame.x, 0x91, 0);
    FUN_004433b0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14, frame.x, 0x7d, 100, 0
        );
    FUN_004432a0((int)(char)(&DAT_0069defc)[DAT_006e8b04 * 0x20], frame.x, 0xb9, 0x28, 0);
    frame.count = 0;
    for (frame.driverloop = 0; frame.driverloop < 0xd; frame.driverloop = frame.driverloop + 1) {
        if ((teams[frame.driverloop].engine == DAT_006e8b04) &&
            (teams[frame.driverloop].control != 2)) {
            if (frame.driverloop != ((&DAT_0069c998)[0] + 0)) {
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
    draw_text((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[DAT_006e8b04 * 0x20]], 0xfa, 0xb9, 0)
        ;
    frame.coord = 0xaa;
    trim_name(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14, frame.filename);
    if (0 <= DAT_0069c998) {
        load_file_block(s_compicon_edy_00717654, frame.bitmap, 0x400,
            teams[DAT_0069c998].logo);
        if (teams[DAT_0069c998].control != 2) {
            text_colour = 10;
            text_colour = 0xe0;
        }
        if (FUN_00452350(teams[DAT_0069c998].engine) != 0) {
            trim_name(&DAT_006b60d0 +
                (char)(&DAT_0069defd)[(unsigned int)teams[DAT_0069c998].engine * 0x20] *
                0x14, frame.filename);
        }
    }
    restore_area(0x1e, 0x148, 200, 0x3c);
    if (teams[player_team].engine == DAT_006e8b04) {
        frame.value = (unsigned int)races_in_season - (int)race_index;
        if ((unsigned int)teams[player_team].engine ==
            (unsigned int)teams[player_team].engine_races_left) {
            if (teams[player_team].engine_races_left != 16) {
                frame.value = frame.value + (teams[player_team].field_007 - 1) * 0x10;
            }
        }
        if (teams[player_team].field_007 == 0) {
            FUN_004f05b0(0xffffffff,
                &DAT_006b60d0 + (unsigned int)teams[player_team].engine * 0x14,
                frame.value);
        }
        else {
            FUN_004f05b0(0, &DAT_006b60d0 + (unsigned int)teams[player_team].engine * 0x14,
                frame.value);
        }
        show_area(0x1e, 0x148, 200, 0x3c);
    }
    if (param_1 != 0) {
        show_area(0x9b, 0x50, 0xfa, 300);
    }
}
