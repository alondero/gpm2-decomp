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
extern char DAT_0071b824;
struct block_314 { char bytes[314]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int use_game_link_handlers();
extern int create_chat_window();
extern int join_link_players();
extern int FUN_005072c0();
extern int FUN_00507f70();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
extern int strcpy();

int FUN_005030d0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int text;
        int local_164;
        int local_160;
        char pad_1[20];
        int local_148;
        char pad_2[284];
        int local_28;
        char player;
        char pad_3[1];
        short local_22;
        char text_2;
        char buffer[19];
        short local_c;
        short local_a;
        char buffer_2[8];
    } _f;
#pragma pack(pop)

    *(struct block_314 *)&_f.local_164 = *(struct block_314 *)link_choice;
    _f.player = 1;
    _f.local_22 = 0;
    _f.text_2 = DAT_0071b824;
    memset(_f.buffer, 0, 0x13);
    _f.local_c = 0x4b00;
    _f.local_a = 2;
    memset(_f.buffer_2, 0, 6);
    _f.local_160 = serial_port_choice;
    _f.local_148 = 5;
    _f.local_148 = 0;
    _f.local_164 = page_choice_1;
    strcpy((int)&_f.text_2, (int)team_names);
    if (param_1 == 0) {
        _f.player = 0;
        _f.local_22 = 1;
        strcpy((int)&_f.text_2, (int)(team_names + 0x14));
    }
    else {
        if (_f.local_28 == 2) {
            return 0;
        }
    }
    if (join_link_players((int)&_f.player) == -1) {
        return 0;
    }
    if (FUN_00507f70((int)&_f.local_164) == 0) {
        LoadStringA(app_instance, 0x3b5c, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        MessageBoxA(link_window, _f.text, link_title, 0x30);
        return 0;
    }
    else {
        if (page_choice_1 != 0x63 && join_link_players((int)&_f.player) == -1) {
            return 0;
        }
        *(int *)link_choice = _f.local_164;
        FUN_005072c0();
        use_game_link_handlers();
        create_chat_window();
    }
    return 1;
}
