// MATCH: exact
// STUCK: oracle emits dead end-of-then jumps after each return-0 in the
// else-if chain (jmp chain-end unreachable); VC2 prunes them in every
// structural variant tried (flat chain, nested braces, independent ifs).
// Oracle function at virtual address 0x00402590.

#include <windows.h>

#include "team.h"

extern short player_team;
extern char ui_mode;
extern int main_window;
extern unsigned char team_bar_shown;
int open_menu();
int close_menu();
int close_toolbar_menu();
int menu_command();

int menu_key_pressed(unsigned short key, int command)
{
    unsigned short aa[3];
    unsigned short ff[3];

    if (team_bar_shown != 0) {
        aa[0] = 0x66;
        aa[1] = 0x6f;
        aa[2] = 0x68;
        ff[0] = 0x46;
        ff[1] = 0x4f;
        ff[2] = 0x48;
        close_toolbar_menu();
        if (ui_mode == 2) {
            close_menu();
        }
        if (aa[0] == key || ff[0] == key) {
            open_menu(1);
            return 0;
        }
        else if (aa[1] == key || ff[1] == key) {
            open_menu(2);
            return 0;
        }
        else if (aa[2] == key || ff[2] == key) {
            open_menu(3);
            return 0;
        }
    } else {
        if (command == 0x64) {
            GetSystemMenu((HWND)main_window, 1);
            MessageBeep(0x10);
            teams[player_team].cash <<= 1;
        }
    }
    if (menu_command(command) != 0) {
        return 0;
    }
    return 1;
}
