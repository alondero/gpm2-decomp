// MATCH: exact
// Oracle function at virtual address 0x004259c0.

#include "event.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char event_index;
extern int page_choice_1;
extern char mechanic_names[];
extern char team_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern int offered_driver;
extern int letter_subject;
extern int illegal_letter_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char staff_kind;
extern int app_instance;
extern char manager_names[];
extern char component_names[];
extern char research_line_names[];
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void draw_illegal_car_letter_page(void)
{
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int text_c;
    int text_3;
    int format_m;
    int format_l;
    int text_2;
    int the_text;
    int format_i;
    int this_format;
    int format_9;
    int text_o;
    int text;
    int text_n;
    int text_m;
    int text_13;
    int text_l;
    int this_text;
    int format_6;
    int format;
    int local_15;
    char trimmed_5[132];
    int the_person;
    int c;
    int other_name;
    int a;
    int morale_j;
    int p;
    char local_8[300];
    int text_9;
    int driver_a;
    int this_count;
    char trimmed_2[132];

    a = 0x5f;
    this_count = 0;
    draw_page_background(0x20);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1996, (int)text_buffer, 0xff);
    format = (int)text_buffer;
    sprintf((int)local_8, format, *(int *)(manager_names + teams[player_team].manager * 4));
    draw_text((int)local_8, 0x91, 0x5e, 0);
    a += 0xf;
    switch (illegal_letter_number) {
    case 0xa:
        driver_a = find_driver(player_team, events[event_index].values[1]) - 1;
        trim_name(driver_name(driver_a), (int)trimmed_5);
        LoadStringA(app_instance, 0x1997, (int)text_buffer, 0xff);
        format_6 = (int)text_buffer;
        sprintf((int)local_8, format_6, (int)trimmed_5);
        a += 0xf;
        draw_text((int)local_8, 0x91, a, 0);
        a += 0xf;
        LoadStringA(app_instance, 0x1998, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        draw_text(this_text, 0x91, a, 0);
        local_15 = events[event_index].values[2];
        for (c = 0; c < 0x1c && a < 0x104 && this_count < 3; c++) {
            p = 0x91;
            if ((local_15 & 1 << (char)c) != 0) {
                if (c < 9) {
                    a += 0xf;
                    draw_text(*(int *)(research_line_names + c * 4), p, a, 0);
                }
                else {
                    a += 0xf;
                    draw_text(((int *)component_names)[c - 9], p, a, 0);
                }
                this_count++;
            }
        }
        if (c != 0x1c) {
            a += 0xf;
            LoadStringA(app_instance, 0x1999, (int)text_buffer, 0xff);
            text_l = (int)text_buffer;
            draw_text(text_l, 0x91, a, 0);
        }
        else {
            if ((local_15 & 1 << (char)c) != 0) {
                a += 0xf;
                LoadStringA(app_instance, 0x199a, (int)text_buffer, 0xff);
                text_13 = (int)text_buffer;
                draw_text(text_13, 0x91, a, 0);
                a += 0xf;
                LoadStringA(app_instance, 0x199b, (int)text_buffer, 0xff);
                text_m = (int)text_buffer;
                draw_text(text_m, 0x91, a, 0);
            }
        }
        a += 0xf;
        LoadStringA(app_instance, 0x199c, (int)text_buffer, 0xff);
        text_n = (int)text_buffer;
        draw_text(text_n, 0x91, a, 0);
        a += 0xa;
        a += 0xf;
        LoadStringA(app_instance, 0x199d, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        draw_text(text, 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, a, 0xb);
        a += 0xf;
        draw_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, a, 0);
        return;
    case 0x48:
    case 0x4c:
        LoadStringA(app_instance, 0x199e, (int)text_buffer, 0xff);
        text_o = (int)text_buffer;
        strcpy((int)local_8, text_o);
        if (staff_kind == 8) {
            text_9 = *(int *)(manager_names + teams[drivers[letter_subject].team].manager * 4);
        }
        else {
            text_9 = *(int *)(manager_names + teams[letter_subject].manager * 4);
        }
        sprintf(strchr((int)local_8, 0), " %s", text_9);
        trim_name((int)local_8, (int)local_8);
        if (staff_kind == 8) {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            format_9 = (int)text_buffer;
            sprintf(strchr((int)local_8, 0), format_9, (int)(team_names + teams[drivers[letter_subject].team].name * 0x14));
        }
        else {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf(strchr((int)local_8, 0), this_format, (int)(team_names + teams[letter_subject].name * 0x14));
        }
        trim_name((int)local_8, (int)local_8);
        a += 0xf;
        draw_text((int)local_8, 0x91, a, 0);
        switch (staff_kind) {
        case 4:
            other_name = (int)(designer_names + (char)designers[letter_subject].id * 0x14);
            break;
        case 5:
            other_name = (int)(engineer_names + (char)engineers[letter_subject].id * 0x14);
            break;
        case 6:
            other_name = (int)(mechanic_names + (char)mechanics[letter_subject].id * 0x14);
            break;
        case 7:
            other_name = (int)(commercial_manager_names + (char)commercial_managers[letter_subject].id * 0x14);
            break;
        case 8:
            other_name = driver_name(letter_subject);
            break;
        }
        trim_name(other_name, (int)trimmed_2);
        LoadStringA(app_instance, 0x19a0, (int)text_buffer, 0xff);
        format_i = (int)text_buffer;
        sprintf((int)local_8, format_i, (int)trimmed_2);
        a += 0xf;
        draw_text((int)local_8, 0x91, a, 0);
        a += 0xf;
        LoadStringA(app_instance, 0x19a1, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        draw_text(the_text, 0x91, a, 0);
        a += 0x1e;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        draw_text(text_2, 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text(text_9, 0x91, a, 0xb);
        a += 0xf;
        draw_text(text_9, 0x91, a, 0);
        return;
    case 0x4a:
        LoadStringA(app_instance, 0x2437, (int)text_buffer, 0xff);
        format_l = (int)text_buffer;
        sprintf((int)local_8, format_l, drivers[offered_driver].contract_races_left);
        a += 0x1e;
        draw_text((int)local_8, 0x91, a, 0);
        a += 0x37;
        draw_coloured_panel_text(driver_name(offered_driver), 0x91, a, 0xb);
        a += 0xf;
        draw_text(driver_name(offered_driver), 0x91, a, 0);
        return;
    case 0x49:
        LoadStringA(app_instance, 0x2436, (int)text_buffer, 0xff);
        format_m = (int)text_buffer;
        sprintf((int)local_8, format_m, drivers[offered_driver].contract_races_left, driver_name(offered_driver));
        a += 0x1e;
        draw_text((int)local_8, 0x91, a, 0);
        text_9 = *(int *)(manager_names + teams[drivers[offered_driver].team].manager * 4);
        a += 0x2d;
        draw_coloured_panel_text(text_9, 0x91, a, 0xb);
        a += 0xf;
        draw_text(text_9, 0x91, a, 0);
        return;
    case 0x47:
        a += 0xf;
        LoadStringA(app_instance, 0x19a3, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        draw_text(text_3, 0x91, a, 0);
        switch (staff_kind) {
        case 4:
            the_person = find_designer(player_team);
            other_name = (int)(designer_names + (char)designers[the_person].id * 0x14);
            morale_j = designers[the_person].morale;
            break;
        case 5:
            the_person = find_engineer(player_team);
            other_name = (int)(engineer_names + (char)engineers[the_person].id * 0x14);
            morale_j = engineers[the_person].morale;
            break;
        case 6:
            the_person = find_mechanic(player_team);
            other_name = (int)(mechanic_names + (char)mechanics[the_person].id * 0x14);
            morale_j = mechanics[the_person].morale;
            break;
        case 7:
            the_person = find_commercial_manager(player_team);
            other_name = (int)(commercial_manager_names + (char)commercial_managers[the_person].id * 0x14);
            morale_j = commercial_managers[the_person].morale;
            break;
        case 8:
            other_name = driver_name(page_choice_1);
            morale_j = (char)drivers[page_choice_1].morale;
            break;
        }
        a += 0xf;
        LoadStringA(app_instance, morale_j * 2 + 0x226, (int)text_buffer, 0xff);
        text_c = (int)text_buffer;
        draw_text(text_c, 0x91, a, 0);
        a += 0xf;
        LoadStringA(app_instance, morale_j * 2 + 0x227, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        draw_text(text_4, 0x91, a, 0);
        a += 0x2d;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        draw_text(text_5, 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text(other_name, 0xb9, a, 0xb);
        a += 0xf;
        draw_text(other_name, 0x91, a, 0);
        a += 0xf;
        switch (staff_kind) {
        case 8:
            LoadStringA(app_instance, 0x19a4, (int)text_buffer, 0xff);
            text_6 = (int)text_buffer;
            draw_text(text_6, 0x91, a, 0);
            break;
        default:
            LoadStringA(app_instance, 4 - staff_kind + 0x12c, (int)text_buffer, 0xff);
            text_7 = (int)text_buffer;
            draw_text(text_7, draw_text("ex-", 0x91, a, 0), a, 0);
            break;
        }
        return;
    }
}
