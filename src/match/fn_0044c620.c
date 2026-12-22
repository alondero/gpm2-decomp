// MATCH: exact
// Oracle function at virtual address 0x0044c620.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "team.h"

extern unsigned int network_player;
extern unsigned char link_players;
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int close_notice(void);
int strcpy();

void FUN_0044c620(int param_1)
{
    struct {
        int outer_mode;
        int inner_mode;
        int format;
        int entity;
        int row;
        int *entry;
        int packet[6];
        int available;
        int mode;
    } f;

    f.row = 0;
    f.available = 1;
    f.mode = *(int *)(param_1 + 0x10);
    f.entry = (int *)(param_1 + 0x20);
    for (; f.row < 4; f.row = f.row + 1) {
        if (f.entry[5] != 0) {
            f.inner_mode = f.mode;
            goto inner_mode_test;
        inner_mode_body:
            do {
                if (*f.entry != 0) {
                    f.available = 0;
                }
                goto inner_mode_done;
            inner_mode_dead:
                goto inner_mode_done;
            inner_mode_test: ;
            } while (f.inner_mode == 2);
            goto inner_mode_done;
        inner_mode_done:
            ;
        }
        f.entry = f.entry + 6;
    }
    f.outer_mode = f.mode;
    goto outer_mode_test;
outer_mode_body:
    do {
        if (f.available == 0) {
            close_notice();
            LoadStringA(app_instance, 0x3a9f, &title_buffer, 0xff);
            f.entity = (int)&title_buffer;
            LoadStringA(app_instance, 0x3aa0, &text_buffer, 0xff);
            f.format = (int)&text_buffer;
            show_message(main_window, f.format, f.entity, 0);
        }
        else {
            f.packet[4] = 3;
            f.packet[0] = page_choice_1;
            f.packet[1] = network_player;
            strcpy(&link_players + network_player * 0x22 + 4,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
            FUN_00506b90(0xfc, 0, f.packet, 0);
        }
        goto function_done;
    outer_mode_dead:
        goto function_done;
    outer_mode_test: ;
    } while (f.outer_mode == 2);
    goto function_done;
function_done:
    ;
}
