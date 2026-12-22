// MATCH: exact
// Oracle function at virtual address 0x00507d60.

extern int DAT_0055d5c0;
extern int notice_window;
extern int DAT_0055d5c8;
extern int notice_kind;
extern int DAT_0055d5d0;
extern int notice_answer;
extern int link_window;
extern int network_player;
extern unsigned char session_type;
extern int DAT_0071b948;
extern int DAT_0071b94c;
extern int DAT_0071b974;
int notice_dialog();
int close_notice();
int FUN_0050a690();
int hold_input();
int get_input_is_held();
int set_cursor();
int strcpy();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance, int name, int owner, int proc, int param);
__declspec(dllimport) int __stdcall GetWindowLongA(int handle, int index);
__declspec(dllimport) int __stdcall SetTimer(int handle, int id, int interval, int proc);

int open_notice(int text, int param_2, int param_3)
{
    int owner;

    owner = link_window;
    if (DAT_0071b974 != 0) {
        return 0;
    }
    close_notice();
    strcpy((char *)&DAT_0055d5c0 + 0x14, text);
    DAT_0055d5c0 = (int)notice_dialog;
    notice_window = CreateDialogParamA(GetWindowLongA(owner, -6), 0x6d, owner, DAT_0055d5c0, 2);
    notice_kind = param_2;
    notice_answer = param_3;
    DAT_0055d5c8 = 0;
    DAT_0055d5d0 = 0;
    if (get_input_is_held() == 0) {
        hold_input();
        DAT_0055d5d0 = 1;
    }
    set_cursor(0x7f02);
    DAT_0071b948 = (int)FUN_0050a690;
    if (network_player == 0 || session_type != 0) {
        DAT_0071b94c = SetTimer(0, 1, 0x61a8, DAT_0071b948);
    } else {
        DAT_0071b94c = SetTimer(0, 1, 0x3a98, DAT_0071b948);
    }
    return notice_window;
}
