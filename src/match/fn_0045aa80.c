// MATCH: exact
// Oracle function at virtual address 0x0045aa80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int unused_0;
extern int DAT_006909e0;
extern int page_choice_3;
extern char newest_legal_part;
extern char DAT_0069f16c;
extern char tick_cross_pictures;
extern short player_team;
extern int graphics_buffer;
extern int DAT_007176c8[];
extern char s_part_part_d_edy_00717988[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void FUN_0045aa80(unsigned int param_1)
{
    int j;
    int the_cache;
    unsigned int local_4;
    unsigned int local_2;
    unsigned char local_1[216];
    int k;
    unsigned char local_f8[16];
    unsigned int shade_2;

    local_1[0] = 3;
    local_1[1] = 3;
    local_1[2] = 3;
    local_1[3] = 3;
    local_1[4] = 4;
    local_1[5] = 4;
    local_1[6] = 4;
    local_1[7] = 4;
    local_1[8] = 4;
    local_1[9] = 4;
    local_1[10] = 4;
    local_1[0xb] = 4;
    local_1[0xc] = 4;
    local_1[0xd] = 4;
    local_1[0xe] = 4;
    local_1[0xf] = 4;
    local_f8[0] = 4;
    local_f8[1] = 4;
    local_f8[2] = 4;
    local_f8[3] = 4;
    local_f8[4] = 5;
    local_f8[5] = 5;
    local_f8[6] = 5;
    local_f8[7] = 5;
    local_f8[8] = 6;
    local_f8[9] = 6;
    local_f8[10] = 6;
    local_f8[0xb] = 6;
    local_f8[0xc] = 6;
    local_f8[0xd] = 6;
    local_f8[0xe] = 6;
    local_f8[0xf] = 6;
    the_cache = DAT_006909e0;
    sprintf((char *)(local_1 + 0x10), s_part_part_d_edy_00717988, page_choice_3);
    local_2 = (unsigned int)teams[0].part_owned[page_choice_3][(player_team * 0xe78 + param_1) | 0];
    if ((int)param_1 >= 0x10) {
    }
    else {
        load_file_block(local_1 + 0x10, graphics_buffer, 0x14a0, local_2);
        if (DAT_006909e0 == param_1) {
            local_4 = 0xb;
            shade_2 = 0;
        }
        else {
            local_4 = 10;
            shade_2 = 0x700;
        }
        k = (*(&DAT_007176c8[0] + ((int)param_1 >> 2)) | 0) + (unsigned int)local_f8[param_1];
        j = (unsigned int)local_1[param_1] + (param_1 & 3) * 0x45 + 0xb6;
        draw_see_through_picture(0, j, k, 0x3c, 0x2c, graphics_buffer, shade_2);
        draw_bevel(j, k, j + 0x3c, k + 0x2c, local_4, local_4, 0);
        if ((int)*(char *)((int)&newest_legal_part + page_choice_3) < (int)param_1) {
            draw_picture(2, j + 0xf, k + 9, 0x28, 0x24, &tick_cross_pictures);
        }
        show_area(j, k, 0x3d, 0x2d);
    }
}
