// MATCH: exact
// Oracle function at virtual address 0x0045a680.

#include "part.h"
#include "team.h"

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
    struct {
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
    } record_9;
    char other_name[52];
    struct {
        char local_40;
        char local_3f;
        char local_3e;
        char local_3d;
    } the_record;
    struct {
        char local_44;
        char local_43;
        char local_42;
        char local_41;
    } record_a;
    struct {
        char local_4c;
        char local_4b;
        char local_4a;
        char local_49;
    } record_b;
    struct {
        char local_48;
        char local_47;
        char local_46;
        char local_45;
    } record_2;
    int top_k;
    int left_j;
    struct {
        char local_58;
        char local_57;
        char local_56;
        char local_55;
    } record_c;
    struct {
        char local_54;
        char local_53;
        char local_52;
        char local_51;
    } this_record;
    struct {
        char local_50;
        char local_4f;
        char local_4e;
        char local_4d;
    } record_3;
    struct {
        char local_68;
        char local_67;
        char local_66;
        char local_65;
    } record_d;
    struct {
        char local_64;
        char local_63;
        char local_62;
        char local_61;
    } record_4;
    struct {
        char local_6c;
        char local_6b;
        char local_6a;
        char local_69;
    } record_5;
    int local_10;
    int part_n;
    int local_6;
    struct {
        char local_70;
        char local_6f;
        char local_6e;
        char local_6d;
    } record_6;
    int shade_6;
    int local_7;

    part_n = 0;
    local_7 = 0;
    this_part_owned = (int)(teams[player_team].part_owned[page_choice_3]);
    record_6.local_70 = 0;
    record_6.local_6f = 0;
    record_6.local_6e = 0;
    record_6.local_6d = 0;
    record_5.local_6c = 1;
    record_5.local_6b = 1;
    record_5.local_6a = 1;
    record_5.local_69 = 1;
    record_d.local_68 = 2;
    record_d.local_67 = 2;
    record_d.local_66 = 2;
    record_d.local_65 = 2;
    record_4.local_64 = 2;
    record_4.local_63 = 2;
    record_4.local_62 = 2;
    record_4.local_61 = 2;
    record_2.local_48 = 3;
    record_2.local_47 = 3;
    record_2.local_46 = 3;
    record_2.local_45 = 3;
    record_a.local_44 = 4;
    record_a.local_43 = 4;
    record_a.local_42 = 4;
    record_a.local_41 = 4;
    the_record.local_40 = 4;
    the_record.local_3f = 4;
    the_record.local_3e = 4;
    the_record.local_3d = 4;
    record_9.local_3c = 4;
    record_9.local_3b = 4;
    record_9.local_3a = 4;
    record_9.local_39 = 4;
    record_c.local_58 = 4;
    record_c.local_57 = 4;
    record_c.local_56 = 4;
    record_c.local_55 = 4;
    this_record.local_54 = 5;
    this_record.local_53 = 5;
    this_record.local_52 = 5;
    this_record.local_51 = 5;
    record_3.local_50 = 6;
    record_3.local_4f = 6;
    record_3.local_4e = 6;
    record_3.local_4d = 6;
    record_b.local_4c = 6;
    record_b.local_4b = 6;
    record_b.local_4a = 6;
    record_b.local_49 = 6;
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
            top_k = *(unsigned char *)((char *)&record_c.local_58 + part_n) + ((int *)part_shelf_y)[part_n >> 2];
            left_j = *(unsigned char *)((char *)&record_2.local_48 + part_n) + (part_n & 3) * 0x45 + 0xb6;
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
            left_j = *(unsigned char *)((char *)&record_2.local_48 + part_n) + (part_n & 3) * 0x45 + 0xb6;
            top_k = *(unsigned char *)((char *)&record_c.local_58 + part_n) + ((int *)part_shelf_y)[part_n >> 2];
            draw_picture(2, left_j + 0xf, top_k + 9, 0x28, 0x24, (int)tick_cross_pictures);
        }
    }
    draw_part_shelf_message(0, 0);
}
