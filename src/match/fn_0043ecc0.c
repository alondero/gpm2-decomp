// MATCH: exact
// Oracle function at virtual address 0x0043ecc0.

#include "driver.h"
#include "team.h"

extern char DAT_0069c860[];
extern int page_choice_2;
extern char DAT_0069f61e[];
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char driver_names[];
extern char text_buffer[];
extern char panel_text[];
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int panel_control;
extern char DAT_007170f8[];
extern char DAT_007170fc[];
extern int draw_panel_control();
extern int close_panel();
extern int driver_name();
extern int draw_driver_rating();
extern int show_driver_history_panel();
extern int show_driver_salary_panel();
extern int show_driver_nationality_panel();
extern int find_driver_with_number();
extern int show_customise_drivers_panel();
extern int show_message();
extern int next_panel_text_field();
extern int toggle_control();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcpy();

void customise_driver_panel_action(void)
{
    int row;
    int local_12;
    char the_text[200];
    char the_trimmed[200];
    int entered_2;
    int the_driver;
    int title_m;
    int format_2;

    switch (panel_control) {
    case -1:
        next_panel_text_field(0x1b, 0x1d);
        return;
    case 0:
    case 0x1a:
        close_panel(4);
        if (panel_control == 0x1a) {
            show_driver_nationality_panel();
        }
        else {
            show_customise_drivers_panel();
        }
        return;
    case 0x1e:
        toggle_control(panel_control, 0);
        if (drivers[page_choice_2].pays_to_drive != 0) {
            drivers[page_choice_2].pays_to_drive = 0;
        }
        else {
            drivers[page_choice_2].pays_to_drive = 1;
        }
        draw_panel_control(panel_control, 1);
        return;
    case 1:
        memcpy((int)(&drivers[page_choice_2]), scratch_buffer, 0xae);
        strcpy(driver_name(page_choice_2), (int)DAT_0069c860);
        close_panel(4);
        show_customise_drivers_panel();
        return;
    case 0x1c:
        entered_2 = atoi((int)(panel_text + 0x578));
        the_driver = find_driver_with_number(entered_2);
        if (the_driver == -1 || the_driver == page_choice_2) {
            *(char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (page_choice_2 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + page_choice_2 * 0xae) * 0xe78) = (char)entered_2;
        }
        else {
            trim_name(driver_name(the_driver), (int)the_trimmed);
            LoadStringA(app_instance, 0x235d, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)the_text, format_2, (int)the_trimmed);
            LoadStringA(app_instance, 0x116d, (int)text_buffer, 0xff);
            title_m = (int)text_buffer;
            show_message(main_window, (int)the_text, title_m, 0);
            sprintf((int)(panel_text + 0x578), (int)DAT_007170f8, *(unsigned char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (page_choice_2 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + page_choice_2 * 0xae) * 0xe78));
            draw_panel_control(0x1c, 0);
        }
        return;
    case 0x1b:
        strcpy((int)(driver_names + (char)drivers[page_choice_2].id * 0x15), (int)(panel_text + 0x546));
        return;
    case 0x1d:
        drivers[page_choice_2].age = atoi((int)(panel_text + 0x5aa));
        drivers[page_choice_2].age = (drivers[page_choice_2].age < 0x2d ? drivers[page_choice_2].age : 0x2d) > 0x12 ? (drivers[page_choice_2].age < 0x2d ? drivers[page_choice_2].age : 0x2d) : 0x12;
        sprintf((int)(panel_text + 0x5aa), (int)DAT_007170fc, drivers[page_choice_2].age);
        draw_panel_control(0x1d, 0);
        return;
    case 0x1f:
        close_panel(4);
        show_driver_history_panel();
        return;
    case 0x20:
        close_panel(4);
        show_driver_salary_panel();
        return;
    default:
        row = (panel_control - 2) / 2;
        local_12 = (int)(DAT_006adb20 + (page_choice_2 + 0) * 0xae + row + 0xb);
        if ((panel_control & 1) != 0) {
            if (*(char *)(local_12) < 4) {
                (*(char *)(local_12))++;
            }
        }
        else {
            if (*(char *)(local_12) > 0) {
                (*(char *)(local_12))--;
            }
        }
        draw_driver_rating(row, 1);
        return;
    }
}
