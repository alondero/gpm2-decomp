// MATCH: exact
// Oracle function at virtual address 0x0044d1e0.

extern char window_title_prefix[];
extern int session_details;
extern char link_choice[];
extern char network_player;
extern int link_teams_dialog_handle;
extern int main_window;
extern int run_timer();
extern int show_career_options_page();
extern int list_link_teams();
extern int centre_window();
extern int read_session_details();
extern int stop_link_play();
extern int close_direct_play_session();
extern int send_link_packet();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int strcpy();
extern int strlen();

int __stdcall link_teams_dialog(int handle, int param_2, int timer, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        char data;
        char player;
        unsigned char wparam;
        char pad_1[1];
        int length;
        int local_8;
        char pad_2[4];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_2) {
    case 0x110:
        centre_window(handle, main_window);
        link_teams_dialog_handle = handle;
        _f.local_14 = GetDlgItem(handle, 0x3f5);
        list_link_teams(_f.local_14);
        _f.local_14 = GetDlgItem(handle, 0x3f7);
        _f.local_8 = read_session_details();
        if (_f.local_8 >= 0) {
            SetWindowTextA(_f.local_14, *(int *)(session_details + 0x30));
        }
        _f.length = strlen(window_title_prefix);
        strcpy((int)(link_choice + 0xfc), *(int *)(session_details + 0x30) + _f.length);
        return 1;
    case 0x113:
        run_timer(timer);
        break;
    case 0x111:
        switch (timer & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)timer >> 0x10 & 0xffff) {
            case 1:
                _f.data = 4;
                _f.player = network_player;
                _f.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                _f.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x150, _f.wparam, 0);
                send_link_packet(0xfc, (int)&_f.data, 3);
                break;
            }
            return 1;
        case 0x3f2:
            link_teams_dialog_handle = 0;
            EndDialog(handle, 0);
            close_direct_play_session();
            stop_link_play();
            show_career_options_page();
            break;
        }
    case 0x10:
        link_teams_dialog_handle = 0;
        EndDialog(handle, 1);
        break;
    }
    return 0;
}
