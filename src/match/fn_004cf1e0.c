// MATCH: exact
// Oracle function at virtual address 0x004cf1e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int network_mode;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int FUN_0042cc20(void);
int show_career_options_page(void);
int FUN_00444910(void);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004a3d60(void);
int FUN_004ab610(void);
int finish_career(void);
int find_ended_team(void);
unsigned int FUN_00504cf0(void);

void FUN_004cf1e0(void)
{
    struct {
        char *second_string;
        char *first_string;
        int index;
    } local;

    if (network_mode != 0) {
        for (local.index = 0; local.index < 4; local.index = local.index + 1) {
            teams[local.index].control = 0;
        }
        page_choice_3 = 0;
        FUN_00504cf0();
    }
    teams[page_choice_2].control = 0;
    if (page_choice_3 == 0x16) {
        LoadStringA(app_instance, 0x1b59, &title_buffer, 0xff);
        local.first_string = (char *)&title_buffer;
        LoadStringA(app_instance, 7000, &text_buffer, 0xff);
        local.second_string = (char *)&text_buffer;
        if (show_message(main_window, local.second_string, local.first_string, 4) == 6) {
            teams[page_choice_2].scenario = 0;
            teams[page_choice_2].control = 1;
        }
    }
    if (FUN_004ab610() == 0) {
        FUN_0042cc20();
        show_career_options_page();
    }
    else {
        page_choice_2 = find_ended_team();
        if (page_choice_2 != -1) {
            finish_career();
        }
        else {
            FUN_00444910();
            FUN_004a3d60();
        }
    }
}
