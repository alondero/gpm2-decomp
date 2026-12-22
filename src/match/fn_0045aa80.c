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
extern char DAT_006b9560;
extern short player_team;
extern int graphics_buffer;
extern int DAT_007176c8[];
extern char s_part_part_d_edy_00717988[];
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int draw_bevel(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_0045aa80(unsigned int param_1)
{
    struct frame {
        int cache_100;
        unsigned int local_100;
        int iVar1;
        unsigned char local_f8 [16];
        unsigned int local_e8;
        int local_e4;
        unsigned int local_e0;
        unsigned char local_dc [216];
    } f;

    f.local_dc[0] = 3;
    f.local_dc[1] = 3;
    f.local_dc[2] = 3;
    f.local_dc[3] = 3;
    f.local_dc[4] = 4;
    f.local_dc[5] = 4;
    f.local_dc[6] = 4;
    f.local_dc[7] = 4;
    f.local_dc[8] = 4;
    f.local_dc[9] = 4;
    f.local_dc[10] = 4;
    f.local_dc[0xb] = 4;
    f.local_dc[0xc] = 4;
    f.local_dc[0xd] = 4;
    f.local_dc[0xe] = 4;
    f.local_dc[0xf] = 4;
    f.local_f8[0] = 4;
    f.local_f8[1] = 4;
    f.local_f8[2] = 4;
    f.local_f8[3] = 4;
    f.local_f8[4] = 5;
    f.local_f8[5] = 5;
    f.local_f8[6] = 5;
    f.local_f8[7] = 5;
    f.local_f8[8] = 6;
    f.local_f8[9] = 6;
    f.local_f8[10] = 6;
    f.local_f8[0xb] = 6;
    f.local_f8[0xc] = 6;
    f.local_f8[0xd] = 6;
    f.local_f8[0xe] = 6;
    f.local_f8[0xf] = 6;
    f.cache_100 = DAT_006909e0;
    sprintf((char *)(f.local_dc + 0x10), s_part_part_d_edy_00717988, page_choice_3);
    f.local_e0 = (unsigned int)teams[0].part_owned[page_choice_3][(player_team * 0xe78 + param_1) | 0];
    if ((int)param_1 >= 0x10) {
    }
    else {
        load_file_block(f.local_dc + 0x10, graphics_buffer, 0x14a0, f.local_e0);
        if (DAT_006909e0 == param_1) {
            f.local_100 = 0xb;
            f.local_e8 = 0;
        }
        else {
            f.local_100 = 10;
            f.local_e8 = 0x700;
        }
        f.iVar1 = (*(&DAT_007176c8[0] + ((int)param_1 >> 2)) | 0) + (unsigned int)f.local_f8[param_1];
        f.local_e4 = (unsigned int)f.local_dc[param_1] + (param_1 & 3) * 0x45 + 0xb6;
        FUN_00409670(0, f.local_e4, f.iVar1, 0x3c, 0x2c, graphics_buffer, f.local_e8);
        draw_bevel(f.local_e4, f.iVar1, f.local_e4 + 0x3c, f.iVar1 + 0x2c, f.local_100, f.local_100, 0);
        if ((int)*(char *)((int)&newest_legal_part + page_choice_3) < (int)param_1) {
            draw_picture(2, f.local_e4 + 0xf, f.iVar1 + 9, 0x28, 0x24, &DAT_006b9560);
        }
        show_area(f.local_e4, f.iVar1, 0x3d, 0x2d);
    }
}
