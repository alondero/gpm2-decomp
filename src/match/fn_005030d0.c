// MATCH: exact
// Oracle function at virtual address 0x005030d0.

extern char link_choice[];
extern int serial_port_choice;
extern int link_window;
extern int link_title;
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
    int text_5;
    struct link_choice link_choice_j;
    int local_28;
    struct {
        char player;
        char pad_3[1];
        short local_22;
    } record_2;
    struct {
        char text_2;
        char buffer[19];
    } the_packet;
    struct {
        short local_c;
        short local_a;
    } the_record;
    char buffer_2[8];

    link_choice_j = *(struct link_choice *)link_choice;
    record_2.player = 1;
    record_2.local_22 = 0;
    the_packet.text_2 = *"";
    memset(the_packet.buffer, 0, 0x13);
    the_record.local_c = 0x4b00;
    the_record.local_a = 2;
    memset(buffer_2, 0, 6);
    link_choice_j.serial_port = serial_port_choice;
    link_choice_j.field_1c = 5;
    link_choice_j.field_1c = 0;
    link_choice_j.service = page_choice_1;
    strcpy((int)&the_packet.text_2, (int)team_names);
    if (as_guest == 0) {
        record_2.player = 0;
        record_2.local_22 = 1;
        strcpy((int)&the_packet.text_2, (int)(team_names + 0x14));
    }
    else {
        if (local_28 == 2) {
            return 0;
        }
    }
    if (join_link_players((int)&record_2.player) == -1) {
        return 0;
    }
    if (connection_is_made((int)&link_choice_j.service) == 0) {
        LoadStringA(app_instance, 0x3b5c, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        MessageBoxA(link_window, text_5, link_title, 0x30);
        return 0;
    }
    else {
        if (page_choice_1 != 0x63 && join_link_players((int)&record_2.player) == -1) {
            return 0;
        }
        *(int *)link_choice = link_choice_j.service;
        FUN_005072c0();
        use_game_link_handlers();
        create_chat_window();
    }
    return 1;
}
