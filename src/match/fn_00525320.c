// MATCH: exact
// Oracle function at virtual address 0x00525320.

#include "control.h"

extern int DAT_0054dfc8;
extern char DAT_006811a0[];
extern char DAT_006811a6[];
extern char DAT_006811aa[];
extern int DAT_0054dfac;
extern char DAT_006811ac[];
extern int DAT_0068ec62;
extern char DAT_0068ec6e[];
extern char page_text[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern short track_number;
extern char DAT_0071c498[];
extern int save_file();
extern int next_page_text_field();
extern int open_race_page();
extern int FUN_005242b0();
extern int FUN_005244d0();
extern int FUN_00524cf0();
extern int FUN_00525030();
extern int FUN_005250c0();
extern int atoi();
extern int sprintf();

void FUN_00525320(void)
{
    int this_control_value;
    int the_control_value;
    int control_value_2;
    short local_8c_p;
    int local_88_a;
    int control_value_a;
    int control_value;
    int p;
    int entered_9;
    int local_74_a;
    char name_9[100];
    int local_c_g;
    int local_8;
    int local_4_l;

    if (active_control == -1) {
        next_page_text_field(1, 2);
    }
    else {
        if (ui_mode == 0xa) {
            control_value = panel_controls[panel_control].value;
        }
        else {
            control_value = page_controls[active_control].value;
        }
        switch (control_value) {
        case 1:
            open_race_page();
            return;
        case 2:
            entered_9 = *(short *)(DAT_006811aa + DAT_0054dfc8 * 0xe);
            local_74_a = entered_9 - *(short *)(DAT_006811aa + DAT_0054dfac * 0xe);
            local_c_g = DAT_0054dfc8 + 1;
            local_4_l = local_c_g;
            if (local_74_a >= 0 || entered_9 >= 0x35b60) {
                while (*(short *)(DAT_006811aa + local_c_g * 0xe) >= entered_9 && local_4_l != local_c_g) {
                    local_c_g++;
                    if (*(short *)DAT_006811a0 <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            else {
                while (*(short *)(DAT_006811aa + local_c_g * 0xe) <= entered_9 && local_4_l != local_c_g) {
                    local_c_g++;
                    if (*(short *)DAT_006811a0 <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            DAT_0054dfac = DAT_0054dfc8;
            DAT_0054dfc8 = local_c_g;
            FUN_00524cf0(1);
            FUN_00525030();
            return;
        case 3:
            FUN_005242b0();
            FUN_00524cf0(1);
            FUN_005250c0(1);
            return;
        case 4:
            sprintf((int)name_9, (int)DAT_0071c498, track_number);
            save_file((int)name_9, (int)DAT_006811a0, 0xf63e);
            return;
        case 5:
        case 6:
            if (ui_mode == 0xa) {
                control_value_a = panel_controls[panel_control].value;
            }
            else {
                control_value_a = page_controls[active_control].value;
            }
            if (control_value_a == 5) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            (*(short *)(DAT_006811a6 + local_c_g * 0xe))++;
            if (*(short *)(DAT_006811a6 + local_c_g * 0xe) >= 0x10) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = 0;
            }
            FUN_005250c0(1);
            return;
        case 0x19:
        case 0x1a:
            if (ui_mode == 0xa) {
                local_88_a = panel_controls[panel_control].value;
            }
            else {
                local_88_a = page_controls[active_control].value;
            }
            if (local_88_a == 0x19) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            local_8c_p = *(short *)(DAT_006811a6 + local_c_g * 0xe);
            (*(short *)(DAT_006811a6 + local_c_g * 0xe))--;
            if (local_8c_p == 0) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = 0xf;
            }
            FUN_005250c0(1);
            return;
        case 7:
            entered_9 = atoi((int)(page_text + 0x32));
            *(short *)(DAT_006811aa + DAT_0054dfac * 0xe) = entered_9;
            return;
        case 8:
            entered_9 = atoi((int)(page_text + 0x64));
            *(short *)(DAT_006811aa + DAT_0054dfc8 * 0xe) = entered_9;
            return;
        case 9:
            local_8 = DAT_0054dfc8 - DAT_0054dfac;
            local_74_a = atoi((int)(page_text + 0x64)) - atoi((int)(page_text + 0x32));
            for (p = 0; local_8 >= p; p++) {
                entered_9 = atoi((int)(page_text + 0x32)) + local_74_a * p / local_8;
                *(short *)(DAT_006811aa + (DAT_0054dfac + p) * 0xe) = entered_9;
            }
            return;
        case 0xa:
        case 0xb:
            if (ui_mode == 0xa) {
                control_value_2 = panel_controls[panel_control].value;
            }
            else {
                control_value_2 = page_controls[active_control].value;
            }
            if (control_value_2 == 0xa) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            *(short *)(DAT_006811ac + local_c_g * 0xe) = 1 - *(short *)(DAT_006811ac + local_c_g * 0xe);
            FUN_005250c0(1);
            return;
        case 0xc:
            for (local_c_g = 0; DAT_0068ec62 > local_c_g; local_c_g++) {
                *(short *)(DAT_0068ec6e + local_c_g * 0xe) <<= 1;
            }
            for (local_c_g = 0; *(short *)DAT_006811a0 > local_c_g; local_c_g++) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) <<= 1;
            }
            return;
        case 0xe:
            DAT_0054dfc8 = *(short *)DAT_006811a0;
            FUN_005250c0(1);
            FUN_00524cf0(1);
            return;
        case 0xf:
        case 0x10:
            if (ui_mode == 0xa) {
                the_control_value = panel_controls[panel_control].value;
            }
            else {
                the_control_value = page_controls[active_control].value;
            }
            if (the_control_value == 0xf) {
                entered_9 = *(short *)(DAT_006811a6 + DAT_0054dfac * 0xe);
            }
            else {
                entered_9 = *(short *)(DAT_006811a6 + DAT_0054dfc8 * 0xe);
            }
            for (local_c_g = DAT_0054dfac; local_c_g <= DAT_0054dfc8; local_c_g++) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = entered_9;
            }
            FUN_005250c0(1);
            return;
        case 0x11:
        case 0x12:
            if (ui_mode == 0xa) {
                this_control_value = panel_controls[panel_control].value;
            }
            else {
                this_control_value = page_controls[active_control].value;
            }
            if (this_control_value == 0x11) {
                entered_9 = *(short *)(DAT_006811ac + DAT_0054dfac * 0xe);
            }
            else {
                entered_9 = *(short *)(DAT_006811ac + DAT_0054dfc8 * 0xe);
            }
            for (local_c_g = DAT_0054dfac; local_c_g <= DAT_0054dfc8; local_c_g++) {
                *(short *)(DAT_006811ac + local_c_g * 0xe) = entered_9;
            }
            FUN_005250c0(1);
            return;
        case 0x1e:
            FUN_005244d0();
            return;
        }
    }
}
