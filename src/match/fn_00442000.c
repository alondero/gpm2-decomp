// MATCH: exact
// Oracle function at virtual address 0x00442000.

#include "team.h"

extern char DAT_0069c8c8[];
extern int page_choice_1;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int show_panel();
extern int close_panel();
extern int draw_choose_engine_row();
extern int return_to_teams_panel();
extern int show_message();
extern int count_engine_teams();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void choose_engine_panel_action(void)
{
    int text_4;
    int title_9;
    int local_c;
    int engine_index;
    int other_engine_2;

    other_engine_2 = teams[page_choice_1].engine;
    switch (panel_control) {
    case 0:
        if (count_engine_teams(*(int *)DAT_0069c8c8) >= 5 && other_engine_2 != *(int *)DAT_0069c8c8) {
            LoadStringA(app_instance, 0x1217, (int)title_buffer, 0xff);
            title_9 = (int)title_buffer;
            LoadStringA(app_instance, 0x1216, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            if (show_message(main_window, text_4, title_9, 0x34) == 6) {
                *(int *)DAT_0069c8c8 = teams[page_choice_1].engine;
                show_panel(0);
                return;
            }
        }
        else {
            local_c = -1;
            if (other_engine_2 != *(int *)DAT_0069c8c8) {
                teams[page_choice_1].engine = *(char *)DAT_0069c8c8;
            }
        }
    case 1:
        close_panel(4);
        return_to_teams_panel();
        return;
    default:
        engine_index = *(int *)DAT_0069c8c8;
        *(int *)DAT_0069c8c8 = panel_control - 2;
        if (engine_index != *(int *)DAT_0069c8c8) {
            draw_choose_engine_row(engine_index, 1);
            draw_choose_engine_row(*(int *)DAT_0069c8c8, 1);
        }
        return;
    }
}
