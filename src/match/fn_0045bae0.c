// MATCH: exact
// Oracle function at virtual address 0x0045bae0.

#include "part.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char newest_legal_part[];
extern char text_buffer[];
extern int control_pictures;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char part_count[];
extern char DAT_007179a0[];
extern char component_names[];
extern int load_file_block();
extern int show_message();
extern int show_message_box();
extern int fitted_part();
extern int chassis_parts_score();
extern int take_spare_parts();
extern int book_payment();
extern int take_mechanics_work();
extern int newest_part();
extern int component_has_choice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int fit_part(int team, int seat, int component, int other_part, int show_picture)
{
    int result_2;
    int this_format;
    int local_14;
    int format;
    int the_component;
    int this_title;
    int part_index;
    int title_3;
    int title;
    char other_name[232];
    int the_text;

    result_2 = 0;
    if (component_has_choice(component) == 0) {
        return 0;
    }
    if (*(unsigned char *)(part_count + component) - 1 == other_part) {
        part_index = newest_part(team, component);
    }
    else {
        part_index = other_part;
    }
    if (part_index >= 0x10) {
        return 0;
    }
    if (*(char *)(newest_legal_part + component) < part_index && teams[team].control == 1) {
        LoadStringA(app_instance, 0x1a50, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)other_name, format, *(int *)(component_names + component * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        title_3 = (int)title_buffer;
        if (show_message(main_window, (int)other_name, title_3, 0x104) == 7) {
            return 0;
        }
    }
    if (take_spare_parts(team, other_part) == 0) {
        LoadStringA(app_instance, 0x3bb1, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)other_name, this_format, *(int *)(component_names + component * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        title = (int)title_buffer;
        show_message_box(main_window, (int)other_name, title, 0);
        return 0;
    }
    local_14 = parts[(component << 4) + other_part].cost;
    if ((unsigned int)teams[team].cash >= local_14 && take_mechanics_work(team, 0xa) == 1) {
        result_2 = 1;
        book_payment(team, 0xf, local_14);
        chassis[team][seat].condition[component] = 0x64;
        if (teams[team].best_part[component] < part_index && component != 0xa) {
            chassis[team][seat].laps_used[component] = 0;
        }
        chassis[team][seat].weight = chassis_parts_score(team, seat);
        fitted_part(team, seat, component, other_part, 1);
        teams[team].best_part[component] = teams[team].best_part[component] > part_index ? teams[team].best_part[component] : part_index;
        if (show_picture == 1 && teams[team].control == 1) {
            if (component >= 0xb) {
                the_component = component - 0xb;
            }
            else {
                the_component = component;
            }
            sprintf((int)other_name, (int)DAT_007179a0, component);
            load_file_block((int)other_name, the_component * 0x14a0 + control_pictures, 0x14a0, other_part);
        }
    }
    else {
        if (teams[team].control == 1) {
            local_14 = parts[(component << 4) + other_part].cost;
            if ((unsigned int)teams[team].cash < local_14) {
                LoadStringA(app_instance, 0x1a53, (int)title_buffer, 0xff);
                this_title = (int)title_buffer;
                LoadStringA(app_instance, 0x1a52, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                show_message(main_window, the_text, this_title, 0);
            }
        }
    }
    return result_2;
}
