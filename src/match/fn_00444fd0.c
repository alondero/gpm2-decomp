// MATCH: exact
// Oracle function at virtual address 0x00444fd0.

extern int page_flags;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_006b4710[];
extern int page_choice_1;
extern char DAT_006b472c[];
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int panel_flags;
extern int FUN_00403630();
extern int FUN_004452f0();
extern int show_area();
extern int restore_area();

void FUN_00444fd0(void)
{
    int local_30_d;
    int local_2c_b;
    int local_28_d;
    int local_24_d;
    int local_1c;
    int local_18_c;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_20;
    int local_4_l;
    int local_14_c;

    if (ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) {
        local_30_d = 0x270f;
        local_28_d = -1;
        for (local_2c_b = 0; local_2c_b < 0xb; local_2c_b++) {
            if ((char)FUN_00403630(*(short *)(DAT_006b4710 + local_2c_b * 2), *(short *)(DAT_006b472c + local_2c_b * 2), *(short *)(DAT_006b4710 + local_2c_b * 2) + 0x3c, *(short *)(DAT_006b472c + local_2c_b * 2) + 0x2c) != 0) {
                local_28_d = local_2c_b;
                break;
            }
        }
        page_choice_1 = local_28_d;
        page_choice_2 = mouse_x - *(short *)(DAT_006b4710 + local_28_d * 2);
        page_choice_3 = mouse_y - *(short *)(DAT_006b472c + local_28_d * 2);
    }
    if (page_choice_1 != -1) {
        local_8 = *(short *)(DAT_006b472c + page_choice_1 * 2);
        local_4_l = *(short *)(DAT_006b4710 + page_choice_1 * 2);
        restore_area(local_4_l, local_8, 0x3c, 0x2c);
        local_14_c = mouse_x - page_choice_2;
        local_20 = mouse_y - page_choice_3;
        local_14_c = (local_14_c < 0x242 ? local_14_c : 0x242) > 0 ? (local_14_c < 0x242 ? local_14_c : 0x242) : 0;
        local_20 = (local_20 < 0x19c ? local_20 : 0x19c) > 0x16 ? (local_20 < 0x19c ? local_20 : 0x19c) : 0x16;
        *(short *)(DAT_006b4710 + page_choice_1 * 2) = local_14_c;
        *(short *)(DAT_006b472c + page_choice_1 * 2) = local_20;
        local_10_f = local_14_c < local_4_l ? local_14_c : local_4_l;
        local_1c = local_20 < local_8 ? local_20 : local_8;
        local_c_g = (local_14_c > local_4_l ? local_14_c : local_4_l) + 0x3c;
        local_18_c = (local_20 > local_8 ? local_20 : local_8) + 0x2c;
        for (local_24_d = 0; local_24_d < 0xb; local_24_d++) {
            if ((*(short *)(DAT_006b4710 + local_24_d * 2) >= local_10_f && *(short *)(DAT_006b4710 + local_24_d * 2) <= local_c_g) || (*(short *)(DAT_006b472c + local_24_d * 2) >= local_1c && *(short *)(DAT_006b472c + local_24_d * 2) <= local_18_c) || (*(short *)(DAT_006b4710 + local_24_d * 2) + 0x3c >= local_10_f && *(short *)(DAT_006b4710 + local_24_d * 2) + 0x3c <= local_c_g) || (*(short *)(DAT_006b472c + local_24_d * 2) + 0x2c >= local_1c && *(short *)(DAT_006b472c + local_24_d * 2) + 0x2c <= local_18_c) || page_choice_1 != local_24_d) {
                FUN_004452f0(local_24_d);
            }
        }
        FUN_004452f0(page_choice_1);
        show_area(local_10_f, local_1c, local_c_g - local_10_f, local_18_c - local_1c);
    }
}
