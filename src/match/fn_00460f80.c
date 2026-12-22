// MATCH: exact
// Oracle function at virtual address 0x00460f80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_00717680;
void show_panel(int param_1);
void close_panel(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int show_build_facility_panel(void);
void book_payment(unsigned int param_1, int param_2, int param_3);
char * money_text(int param_1);
int sprintf();

void build_facility_panel_action(void)
{
    struct {
        int caption;
        int format;
        int entity;
        int low_format;
        int low_entity;
        int zero;
        char text[200];
    } f;

    f.zero = 0;
    switch (panel_control) {
    case 0:
        close_panel(0);
        break;
    default:
        if (ui_mode == '\n') {
            page_choice_1 = panel_controls[panel_control].value;
        }
        else {
            page_choice_1 = page_controls[active_control].value;
        }
        show_panel(0);
        break;
    case 1:
        if (teams[player_team].cash <
            *(unsigned int *)(&DAT_00717680 + page_choice_1 * 4)) {
            LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
            f.low_entity = (int)&title_buffer;
            LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
            f.low_format = (int)&text_buffer;
            show_message(main_window, f.low_format, f.low_entity, 0);
        }
        else {
            LoadStringA(app_instance, page_choice_1 + 0x1cca, &title_buffer, 0xff);
            f.entity = (int)&title_buffer;
            LoadStringA(app_instance, 0x1cd5, &text_buffer, 0xff);
            f.format = (int)&text_buffer;
            sprintf(f.text, f.format, f.entity,
                money_text(*(int *)(&DAT_00717680 + page_choice_1 * 4)), &title_buffer);
            LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
            f.caption = (int)&text_buffer;
            if (show_message(main_window, f.text, f.caption, 4) == 6) {
                book_payment((int)player_team, 0x1b, *(int *)(&DAT_00717680 + page_choice_1 * 4));
                if (teams[player_team].cash != 0) {
                    teams[player_team].facility_state[page_choice_1] = 1;
                    teams[player_team].facility_races_left[page_choice_1] = 0x10;
                    unsaved_changes = 1;
                }
                close_panel(4);
                if (teams[player_team].facility_state[page_choice_1] == 1) {
                    disable_control(page_choice_1 + 4);
                }
                show_page(4);
                show_build_facility_panel();
            }
        }
        break;
    }
}
