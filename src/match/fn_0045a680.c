// MATCH: exact
// Oracle function at virtual address 0x0045a680.

#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern short page_context;
extern int marked_part;
extern int page_choice_3;
extern char newest_legal_part[];
extern char tick_cross_pictures[];
extern short player_team;
extern int graphics_buffer;
extern char team_bar_shown;
extern char part_shelf_y[];
extern int load_file();
extern int load_file_block();
extern int draw_bevel();
extern int draw_picture();
extern int draw_see_through_picture();
extern int load_backdrop();
extern int draw_part_shelf_message();
extern int sprintf();

void draw_part_shelf_panel(void)
{
    int this_part_owned;
    unsigned char local_48_3[16];
    char other_name[52];
    unsigned char local_58_k[16];
    int top_k;
    int left_j;
    char local_70_m[16];
    int local_10;
    int part_n;
    int local_6;
    int shade_6;
    int local_7;

    part_n = 0;
    local_7 = 0;
    this_part_owned = (int)(teams[player_team].part_owned[page_choice_3]);
    local_70_m[0] = 0;
    local_70_m[1] = 0;
    local_70_m[2] = 0;
    local_70_m[3] = 0;
    local_70_m[4] = 1;
    local_70_m[5] = 1;
    local_70_m[6] = 1;
    local_70_m[7] = 1;
    local_70_m[8] = 2;
    local_70_m[9] = 2;
    local_70_m[10] = 2;
    local_70_m[11] = 2;
    local_70_m[12] = 2;
    local_70_m[13] = 2;
    local_70_m[14] = 2;
    local_70_m[15] = 2;
    local_48_3[0] = 3;
    local_48_3[1] = 3;
    local_48_3[2] = 3;
    local_48_3[3] = 3;
    local_48_3[4] = 4;
    local_48_3[5] = 4;
    local_48_3[6] = 4;
    local_48_3[7] = 4;
    local_48_3[8] = 4;
    local_48_3[9] = 4;
    local_48_3[10] = 4;
    local_48_3[11] = 4;
    local_48_3[12] = 4;
    local_48_3[13] = 4;
    local_48_3[14] = 4;
    local_48_3[15] = 4;
    local_58_k[0] = 4;
    local_58_k[1] = 4;
    local_58_k[2] = 4;
    local_58_k[3] = 4;
    local_58_k[4] = 5;
    local_58_k[5] = 5;
    local_58_k[6] = 5;
    local_58_k[7] = 5;
    local_58_k[8] = 6;
    local_58_k[9] = 6;
    local_58_k[10] = 6;
    local_58_k[11] = 6;
    local_58_k[12] = 6;
    local_58_k[13] = 6;
    local_58_k[14] = 6;
    local_58_k[15] = 6;
    load_backdrop("shelves.pcx", 0x34);
    if (page_context != 5 && page_context != 7) {
        team_bar_shown = 1;
    }
    sprintf((int)other_name, "part\\part%d.edy", page_choice_3);
    load_file((int)other_name, graphics_buffer, 0xa500);
    for (; part_n < 0x10; part_n++) {
        if (*(unsigned char *)(this_part_owned) >= 8) {
            local_10 = *(unsigned char *)(this_part_owned) - 8;
        }
        else {
            local_10 = *(unsigned char *)(this_part_owned);
        }
        if (parts[(page_choice_3 << 4) + part_n].cost >= 0 && *(unsigned char *)(this_part_owned) != 0x10) {
            if (marked_part == part_n) {
                local_6 = 0xb;
                shade_6 = 0;
            }
            else {
                local_6 = 0xa;
                shade_6 = 0x700;
            }
            top_k = local_58_k[part_n] + ((int *)part_shelf_y)[part_n >> 2];
            left_j = local_48_3[part_n] + (part_n & 3) * 0x45 + 0xb6;
            draw_see_through_picture(local_10 * 2, left_j, top_k, 0x3c, 0x2c, graphics_buffer, shade_6);
            draw_bevel(left_j, top_k, left_j + 0x3c, top_k + 0x2c, local_6, local_6, 0);
        }
        this_part_owned++;
        if (*(unsigned char *)(this_part_owned) >= 8 && local_7 == 0) {
            load_file_block((int)other_name, graphics_buffer, 0xa500, 1);
            local_7 = 1;
        }
    }
    for (part_n = 0; part_n < 0x10; part_n++) {
        if (parts[(page_choice_3 << 4) + part_n].cost >= 0 && teams[player_team].part_owned[page_choice_3][part_n] != 0x10 && *(char *)(newest_legal_part + page_choice_3) < part_n) {
            left_j = local_48_3[part_n] + (part_n & 3) * 0x45 + 0xb6;
            top_k = local_58_k[part_n] + ((int *)part_shelf_y)[part_n >> 2];
            draw_picture(2, left_j + 0xf, top_k + 9, 0x28, 0x24, (int)tick_cross_pictures);
        }
    }
    draw_part_shelf_message(0, 0);
}
