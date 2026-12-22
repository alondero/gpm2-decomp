// MATCH: exact
// Oracle function at virtual address 0x0045e370.

#include "chassis.h"

extern unsigned char DAT_00680410;
extern char DAT_00680600[];
extern char DAT_00680602[];
extern char DAT_00680620[];
extern char DAT_00680622[];
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern char DAT_00680f90[];
extern unsigned short DAT_00681192;
extern unsigned short DAT_006907de;
extern char DAT_006907e0[];
extern char DAT_006909d9;
extern int DAT_006909dc;
extern unsigned short DAT_006909e4;
extern int page_choice_2;
extern short player_team;
extern int glyph_index;
extern int draw_line();
extern int stop_page_timer();
extern int show_area();
extern int FUN_0045e230();
extern int restore_area();
extern int rand();

void FUN_0045e370(void)
{
    unsigned char local_4;
    int front_wing_9;
    int left_2;
    int local_2;
    int top_6;
    unsigned char local_8;
    int rear_wing_2;
    int i;
    int j;
    int this_bottom;
    int local_3;
    int this_right;
    int local_1;

    local_8 = 0;
    if (DAT_006909dc == 3) {
        if (DAT_00680f80 > 8) {
            DAT_00680f80 -= 8;
        }
        else {
            DAT_00680f80 = 0;
        }
        if (DAT_00680f7c > 7) {
            DAT_00680f7c -= 7;
        }
        else {
            DAT_00680f7c = 0;
            if (DAT_00680f80 == 0) {
            }
        }
    }
    else {
        if (DAT_006909dc == 1) {
            if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f80) {
                DAT_00680f80 += 8;
            }
            else {
                local_8 = 1;
            }
            if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                DAT_00680f7c += 7;
            }
            else {
                if (local_8 == 1) {
                    DAT_006909dc = 2;
                }
            }
            DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
            DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
        }
        else {
            if (DAT_006909dc == 2) {
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                        DAT_00680f7c += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f7c -= rand() * 6 / 0x7fff;
                    }
                }
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f80) {
                        DAT_00680f80 += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f80 -= rand() * 6 / 0x7fff;
                    }
                }
                DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
                DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
            }
        }
    }
    i = 0x3e7;
    j = 0x3e7;
    this_right = 0;
    this_bottom = 0;
    local_1 = 0;
    local_3 = 0;
    glyph_index = 0xb;
    for (local_2 = DAT_006909e4; DAT_00681192 - 0x18 > local_2; local_2 += 0x18) {
        left_2 = *(unsigned short *)(DAT_00680600 + local_2 * 4);
        top_6 = *(unsigned short *)(DAT_00680602 + local_2 * 4);
        this_right = *(unsigned short *)(DAT_00680620 + local_2 * 4);
        this_bottom = *(unsigned short *)(DAT_00680622 + local_2 * 4);
        i = (left_2 < this_right ? left_2 : this_right) < i ? (left_2 < this_right ? left_2 : this_right) : i;
        j = ((&top_6)[0] < this_bottom ? (&top_6)[0] : this_bottom) < j ? ((&top_6)[0] < this_bottom ? (&top_6)[0] : this_bottom) : j;
        local_1 = (local_1 > this_right ? local_1 : this_right) > left_2 ? (local_1 > this_right ? local_1 : this_right) : left_2;
        local_3 = (local_3 > this_bottom ? local_3 : this_bottom) > top_6 ? (local_3 > this_bottom ? local_3 : this_bottom) : top_6;
        draw_line(left_2, top_6, this_right, this_bottom, 0xdc);
        draw_line(left_2 + 5, top_6 - 0xa, this_right + 5, this_bottom - 0xa, 0xb);
        draw_line(left_2 + 3, top_6 - 5, this_right + 3, this_bottom - 5, 0xa);
    }
    show_area(0x1e, 0x8c, 0x258, 0xc8);
    for (local_2 = DAT_006909e4; DAT_00681192 - 0x18 > local_2; local_2 += 0x18) {
        left_2 = *(unsigned short *)(DAT_00680600 + local_2 * 4);
        top_6 = *(unsigned short *)(DAT_00680602 + local_2 * 4);
        this_right = *(unsigned short *)(DAT_00680620 + local_2 * 4);
        this_bottom = *(unsigned short *)(DAT_00680622 + local_2 * 4);
        i = left_2 < this_right ? left_2 : this_right;
        j = ((&top_6)[0] < this_bottom ? (&top_6)[0] : this_bottom) - 0xa;
        local_1 = (left_2 > this_right ? left_2 : this_right) + 5;
        local_3 = ((&top_6)[0] > this_bottom ? (&top_6)[0] : this_bottom) + 5;
        restore_area(i, j, local_1 - i, local_3 - j);
    }
    DAT_006909e4 = DAT_006909e4 + 8;
    if (DAT_006909dc == 3) {
        if (DAT_00681192 < DAT_006909e4) {
            stop_page_timer();
            DAT_006909dc = 0;
            goto LAB_0045e8f1;
        }
    LAB_0045e8f1:
        ;
    }
    else {
        if (DAT_006907de > DAT_00681192) {
            DAT_00681192 = DAT_00681192 + 8;
        }
        if (DAT_006909e4 >= 0x18) {
            DAT_006909e4 = 0;
        }
    }
    if ((unsigned char)DAT_006909d9 < 0x32 || DAT_006909dc == 3) {
        FUN_0045e230(1);
        local_4 = DAT_006909d9;
        DAT_006909d9++;
        if (local_4 >= 0x31) {
            DAT_006909dc = 4;
        }
    }
    else {
        if (DAT_006909dc == 4) {
            if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) > DAT_00680f80) {
                DAT_00680f80++;
            }
            else {
                if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) < DAT_00680f80) {
                    DAT_00680f80--;
                }
            }
            if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) > DAT_00680f7c) {
                DAT_00680f7c++;
            }
            else {
                if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) < DAT_00680f7c) {
                    DAT_00680f7c--;
                }
            }
            FUN_0045e230(1);
        }
        else {
            DAT_00680f80 = *(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc);
            DAT_00680f7c = *(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc);
            front_wing_9 = chassis[player_team][page_choice_2].front_wing;
            rear_wing_2 = chassis[player_team][page_choice_2].rear_wing;
            if (front_wing_9 < 1 && rear_wing_2 < 1) {
                DAT_00680f80 -= 0x19;
                DAT_00680f7c -= 0x19;
            }
            if ((rear_wing_2 + 0) < front_wing_9) {
                if (front_wing_9 - rear_wing_2 > 0x1e) {
                    DAT_00680f80 -= (front_wing_9 - rear_wing_2) + 0xf >> 2;
                    DAT_00680f7c -= (front_wing_9 - rear_wing_2) + 0xf >> 2;
                }
            }
            else {
                if (rear_wing_2 - front_wing_9 > 0x1e) {
                    DAT_00680f80 -= (rear_wing_2 - front_wing_9) + 0xf >> 2;
                    DAT_00680f7c -= (rear_wing_2 - front_wing_9) + 0xf >> 2;
                }
            }
            FUN_0045e230(1);
        }
    }
}
