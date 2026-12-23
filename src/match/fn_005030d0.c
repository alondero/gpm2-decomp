// MATCH: exact
// Oracle function at virtual address 0x005030d0.

#include "network_state.h"
#include "text.h"

extern char link_choice[];
extern int serial_port_choice;
extern int page_choice_1;
extern char team_names[];
extern char text_buffer[];
extern int app_instance;
#pragma pack(push, 1)
struct link_choice { int service; int serial_port; char unknown_08[20]; int field_1c; char unknown_20[282]; };
#pragma pack(pop)
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int use_game_link_handlers();
extern int create_chat_window();
extern int join_link_players();
extern int FUN_005072c0();
extern int connection_is_made();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
extern int strcpy();

int connect_to_player(int as_guest)
{
    struct link_choice this_link_choice;
    int never_set;
    struct {
        char player;
        char pad_3[1];
        short flag;
    } player_kind;
    char team_name[20];
    struct {
        short speed;
        short port;
    } serial_settings;
    char buffer_2[8];

    this_link_choice = *(struct link_choice *)link_choice;
    player_kind.player = 1;
    player_kind.flag = 0;
    team_name[0] = *"";
    memset(&team_name[1], 0, 0x13);
    serial_settings.speed = 0x4b00;
    serial_settings.port = 2;
    memset(buffer_2, 0, 6);
    this_link_choice.serial_port = serial_port_choice;
    this_link_choice.field_1c = 5;
    this_link_choice.field_1c = 0;
    this_link_choice.service = page_choice_1;
    strcpy((int)team_name, (int)team_names);
    if (as_guest == 0) {
        player_kind.player = 0;
        player_kind.flag = 1;
        strcpy((int)team_name, (int)(team_names + 0x14));
    }
    else {
        if (never_set == 2) {
            return 0;
        }
    }
    if (join_link_players((int)&player_kind.player) == -1) {
        return 0;
    }
    if (connection_is_made((int)&this_link_choice.service) == 0) {
        MessageBoxA(network.window, load_text(0x3b5c), network.title, 0x30);
        return 0;
    }
    else {
        if (page_choice_1 != 0x63 && join_link_players((int)&player_kind.player) == -1) {
            return 0;
        }
        *(int *)link_choice = this_link_choice.service;
        FUN_005072c0();
        use_game_link_handlers();
        create_chat_window();
    }
    return 1;
}
