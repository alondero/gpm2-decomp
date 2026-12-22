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
extern int FUN_00441e90();
extern int FUN_00443f30();
extern int show_message();
extern int FUN_00452350();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void choose_engine_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int local_c;
        int engine;
        int other_engine;
    } _f;
#pragma pack(pop)

    _f.other_engine = teams[page_choice_1].engine;
    switch (panel_control) {
    case 0:
        if (FUN_00452350(*(int *)DAT_0069c8c8) >= 5 && _f.other_engine != *(int *)DAT_0069c8c8) {
            LoadStringA(app_instance, 0x1217, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x1216, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            if (show_message(main_window, _f.text, _f.title, 0x34) == 6) {
                *(int *)DAT_0069c8c8 = teams[page_choice_1].engine;
                show_panel(0);
                return;
            }
        }
        else {
            _f.local_c = -1;
            if (_f.other_engine != *(int *)DAT_0069c8c8) {
                teams[page_choice_1].engine = *(char *)DAT_0069c8c8;
            }
        }
    case 1:
        close_panel(4);
        FUN_00443f30();
        return;
    default:
        _f.engine = *(int *)DAT_0069c8c8;
        *(int *)DAT_0069c8c8 = panel_control - 2;
        if (_f.engine != *(int *)DAT_0069c8c8) {
            FUN_00441e90(_f.engine, 1);
            FUN_00441e90(*(int *)DAT_0069c8c8, 1);
        }
        return;
    }
}
