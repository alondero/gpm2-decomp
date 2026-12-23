// MATCH: exact
// Oracle function at virtual address 0x004e1190.

#include "text.h"
#include "rules.h"
#include "sponsor.h"
#include "chassis.h"
#include "team.h"

extern unsigned char advice_number;
extern char text_file_buffer[];
extern char setup_error_found;
extern char advice_was_written;
extern int reported_car;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069ced4[];
extern unsigned short DAT_0069cefc;
extern unsigned short game_options;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern int has_setup_ideas;
extern char component_names[];
extern char sponsor_names[];
extern char research_line_names[];
extern int part_name();
extern int trim_name();
extern int sponsor_is_available();
extern int brake_balance_error();
extern int chassis_is_too_heavy();
extern int top_gear_is_wrong();
extern int gear_ratio_error();
extern int tyre_pressure_error();
extern int centre_of_gravity_error();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcat();
extern int strcpy();
extern int strrchr();

void write_setup_advice(int format)
{
    char unused_21[296];
    int part_j;
    int flag_7;
    int local_9;
    int found_8;
    int k;
    char unused_18[296];
    int other_part;
    char text_a;
    char unused_16[296];
    int local_8;
    int local_4;
    char unused_2[296];
    int roll_o;
    int flag_8;
    int condition_o;
    int other_component_8;
    int name_number_a;
    int n;
    int local_1[9];
    char text_j[5000];
    int component_o;
    int name_m;
    int line_progress_n;
    char this_text;
    int local_2[9];
    char trimmed_6;
    char text;
    int local_12;

    flag_7 = 0;
    local_1[0] = 0x3e8;
    local_1[1] = 0x3e8;
    local_1[2] = 0x7d0;
    local_1[3] = 0x32;
    local_1[4] = 0xa;
    local_1[5] = 0xc8;
    local_1[6] = 0x15e;
    local_1[7] = 0x64;
    local_1[8] = 0x1f4;
    local_2[0] = 0x1f4;
    local_2[1] = 0x1f4;
    local_2[2] = 0x1f4;
    local_2[3] = 0xa;
    local_2[4] = 5;
    local_2[5] = 0x32;
    local_2[6] = 0x32;
    local_2[7] = 0xa;
    local_2[8] = 0x19;
    name_m = 0;
    flag_8 = 0;
    switch (advice_number) {
    case 0x26:
    case 0x27:
        advice_was_written = 0;
        setup_error_found = 0;
        if (has_setup_ideas == 0 && (game_options & 8) == 0) {
            strcpy((int)text_file_buffer, load_text(0x22ba));
            return;
        }
        if (advice_number == 0x26) {
            switch (brake_balance_error(player_team, reported_car)) {
            case 1:
                strcpy((int)&this_text, load_text(0x23b6));
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
                break;
            case 2:
                strcpy((int)&this_text, load_text(0x23b7));
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
                break;
            }
            if (top_gear_is_wrong(player_team, reported_car) > 0) {
                switch (gear_ratio_error(player_team, reported_car)) {
                case 1:
                    strcpy((int)&this_text, load_text(0x3b5a));
                    break;
                case 2:
                    strcpy((int)&this_text, load_text(0x3b59));
                    break;
                case 3:
                    strcpy((int)&this_text, load_text(0x3b5b));
                    break;
                default:
                    strcpy((int)&this_text, load_text(0x242e));
                    break;
                }
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
            }
        }
        else {
            switch (tyre_pressure_error(player_team, reported_car)) {
            case 1:
                strcat((int)text_file_buffer, load_text(0x2435));
                advice_was_written = 1;
                break;
            case 2:
                strcat((int)text_file_buffer, load_text(0x2434));
                advice_was_written = 1;
                break;
            }
            if (chassis_is_too_heavy(player_team, reported_car) == 1) {
                strcpy((int)&this_text, load_text(0x23b5));
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
            }
            else {
                switch (centre_of_gravity_error(player_team, reported_car)) {
                case 1:
                    strcpy((int)&this_text, load_text(0x23b8));
                    strcat((int)text_file_buffer, (int)&this_text);
                    advice_was_written = 1;
                    break;
                case 2:
                    strcpy((int)&this_text, load_text(0x23b9));
                    strcat((int)text_file_buffer, (int)&this_text);
                    advice_was_written = 1;
                    break;
                }
            }
            roll_o = wing_reference_angle();
            if (chassis[player_team][reported_car].rear_wing < roll_o) {
                strcpy((int)&this_text, load_text(0x2426));
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
                flag_8 = 1;
            }
            if (chassis[player_team][reported_car].rear_wing > roll_o) {
                strcpy((int)&this_text, load_text(0x23bb));
                strcat((int)text_file_buffer, (int)&this_text);
                flag_8 = 1;
                advice_was_written = 1;
            }
            roll_o = wing_angle_for_weather();
            if (chassis[player_team][reported_car].front_wing < roll_o) {
                strcpy((int)&this_text, load_text(0x2427));
                advice_was_written = 1;
                strcat((int)text_file_buffer, (int)&this_text);
                flag_8 = 1;
            }
            if (chassis[player_team][reported_car].front_wing > roll_o) {
                strcpy((int)&this_text, load_text(0x23ba));
                strcat((int)text_file_buffer, (int)&this_text);
                advice_was_written = 1;
                flag_8 = 1;
            }
        }
        roll_o = rand() * 0x14 / 0x7fff;
        if (advice_number == 0x26) {
            local_9 = 0;
            local_12 = 7;
        }
        else {
            if (advice_number == 0x27) {
                local_9 = 0xb;
                local_12 = 0x12;
            }
        }
        condition_o = 0x64;
        for (component_o = local_9; component_o <= local_12; component_o++) {
            if (chassis[page_choice_1][page_choice_2].condition[component_o] < condition_o) {
                condition_o = chassis[page_choice_1][page_choice_2].condition[component_o];
                other_component_8 = component_o;
            }
        }
        if (condition_o < 0x14) {
            sprintf((int)&this_text, load_text(0x23bc), *(int *)(component_names + other_component_8 * 4));
            strcat((int)text_file_buffer, (int)&this_text);
            advice_was_written = 1;
        }
        else {
            if (roll_o > 5 && roll_o < 0xc) {
                for (component_o = local_9; component_o < local_12; component_o++) {
                    part_name(player_team, reported_car, component_o, 0, (int)&other_part);
                    for (part_j = rules.newest_legal_part[component_o] - 1; part_j >= 0; part_j--) {
                        name_number_a = ((unsigned char (*)[16])(&teams[player_team].part_owned[0][part_j]))[component_o][0];
                        if (name_number_a != 0x10 && name_number_a > other_part && rules.newest_legal_part[component_o] >= name_number_a) {
                            name_m = part_name(player_team, reported_car, component_o, name_number_a, (int)&other_part);
                            local_8 = *(int *)(component_names + component_o * 4);
                            part_j = 0;
                        }
                    }
                }
                if (local_8 != 0 && name_m != 0) {
                    sprintf((int)&this_text, load_text(0x22bc), local_8, name_m);
                    strcat((int)text_file_buffer, (int)&this_text);
                    advice_was_written = 1;
                }
            }
        }
        if (setup_error_found == 0 && advice_was_written == 0) {
            strcat((int)text_file_buffer, load_text(0x22bb));
        }
        if (rand() * 0x19 / 0x7fff < 1) {
            has_setup_ideas = 0;
        }
        else {
            has_setup_ideas = 1;
        }
        return;
    case 0x25:
        local_4 = -1;
        for (component_o = 0; component_o < 0x1a; component_o++) {
            if (sponsor_is_available(player_team, component_o, 0x10) != 0) {
                if (sponsors[component_o].team != player_team) {
                    sprintf((int)&this_text, load_text(0x22bd), *(int *)(sponsor_names + component_o * 4));
                    strcpy((int)text_file_buffer, (int)&this_text);
                    break;
                }
            }
            else {
                if (sponsors[component_o].team == player_team) {
                    sprintf((int)&this_text, load_text(0x22be), *(int *)(sponsor_names + component_o * 4));
                    strcpy((int)text_file_buffer, (int)&this_text);
                    break;
                }
            }
        }
        if (component_o == 0x1a) {
            if (teams[player_team].cash < 0xf4240) {
                strcpy((int)text_file_buffer, load_text(0x22bf));
            }
            else {
                for (n = 0; n < 0x1a; n++) {
                    if ((local_4 == -1 || sponsors[n].money_left > sponsors[local_4].money_left) && (int)((unsigned int)sponsors[n].budget >> 1) <= sponsors[n].money_left) {
                        local_4 = n;
                    }
                }
                if (local_4 > -1) {
                    sprintf((int)&this_text, load_text(0x22c0), trim_name(*(int *)(sponsor_names + local_4 * 4), (int)&trimmed_6));
                    strcpy((int)text_file_buffer, (int)&this_text);
                    return;
                }
                else {
                    strcpy((int)text_file_buffer, load_text(0x22c1));
                    return;
                }
            }
        }
        return;
    case 0x21:
        this_text = 0;
        trimmed_6 = 0;
        text = 0;
        roll_o = 0;
        for (component_o = 0; component_o < 9; component_o++) {
            if ((1 << component_o & rules.banned_driver_aids) != 0) {
                roll_o++;
                strcat((int)&this_text, *(int *)(research_line_names + component_o * 4));
                strcat((int)&this_text, ", ");
                if (roll_o % 3 == 0) {
                    strcat((int)&this_text, "~");
                }
            }
        }
        found_8 = strrchr((int)&this_text, 0x2c);
        *(char *)(found_8) = 0x2e;
        found_8++;
        *(char *)(found_8) = 0;
        text_a = 0;
        for (k = 0; k < 9; k++) {
            line_progress_n = teams[player_team].line_progress[k] / 0xa * local_2[k] + local_1[k];
            if (teams[player_team].line_done[k].design >= line_progress_n >> 1) {
                strcat((int)&text_a, *(int *)(research_line_names + k * 4));
                strcat((int)&text_a, ",");
                if (teams[player_team].line_done[k].engineering >= line_progress_n >> 1) {
                    strcat((int)&text, *(int *)(research_line_names + k * 4));
                    strcat((int)&text, ",");
                }
            }
            if (teams[player_team].line_progress[k] != 0) {
                flag_7 = 1;
            }
        }
        if (text_a != 0) {
            found_8 = strrchr((int)&text_a, 0x2c);
            *(char *)(found_8) = 0x2e;
            found_8++;
            *(char *)(found_8) = 0;
            sprintf((int)&trimmed_6, load_text(0x239a), (int)&text_a);
            if (text != 0) {
                found_8 = strrchr((int)&text, 0x2c);
                *(char *)(found_8) = 0x2e;
                found_8++;
                *(char *)(found_8) = 0;
                strcpy((int)&text_a, (int)&text);
                sprintf((int)&text, load_text(0x239b), (int)&text_a);
            }
            else {
                text = 0;
            }
        }
        else {
            strcpy((int)&trimmed_6, load_text(0x22c1));
            text = 0;
        }
        if (flag_7 == 0) {
        }
        strcpy((int)&trimmed_6, load_text(0x239e));
        sprintf((int)text_j, format, (int)&this_text, (int)&trimmed_6, (int)&text);
        strcpy(format, (int)text_j);
        return;
    default:
        return;
    }
}
