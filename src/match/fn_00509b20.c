// MATCH: exact
// Oracle function at virtual address 0x00509b20.

extern char DAT_0055d414;
extern int notice_kind;
extern int notice_answer;
extern char DAT_0055dbd0;
extern int file_being_sent;
extern int DAT_0055dc38;
extern int DAT_0055dc3c;
extern int DAT_0055dbe0;
extern int DAT_0054e800;
extern int link_window;
extern int link_app;
extern int (*link_packet_handler)();
extern int page_flags;
extern int page_event;
extern int DAT_0071b974;
extern int DAT_0071b978;
extern char DAT_0071b98c;
extern char DAT_0071b990;
extern int DAT_0071b9a4;
extern int DAT_0071b9a8;
int clear_icon_bar();
int notice_dialog();
int FUN_00507950();
int FUN_005079b0();
void close_waiting_notice();
void __fastcall FUN_0053a4e0(int value);
int FUN_0053a290();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance, int name, int owner, int proc, int param);
__declspec(dllimport) int __stdcall DestroyWindow(int handle);

void send_file_over_serial(void)
{
    int this_rr;
    int the_owner;
    int cb_7;
    char unused_2[12];
    int the_state;
    char the_qq[8];
    int the_ptr;

    the_owner = link_window;
    DAT_0071b990 = 0;
    DAT_0071b98c = 1;
    DAT_0071b978 = 1;
    DAT_0055dbd0 = 0;
    the_state = link_app;
    the_ptr = (int)&file_being_sent;
    DAT_0055dbe0 = the_ptr;
    notice_kind = 1;
    notice_answer = 0;
    FUN_0053a4e0(DAT_0071b9a4);
    cb_7 = (int)notice_dialog;
    DAT_0071b9a8 = CreateDialogParamA(0, 0x6d, the_owner, cb_7, 1);
    this_rr = FUN_0053a290(*(int *)(the_state + 0x866), (int)&DAT_0054e800, (int)FUN_00507950, (int)FUN_005079b0, 0);
    DestroyWindow(DAT_0071b9a8);
    DAT_0071b98c = 0;
    DAT_0071b978 = 0;
    close_waiting_notice();
    DAT_0055d414 = 0;
    DAT_0071b974 = 0;
    if (DAT_0055dc3c == 0xfb) {
        *(int *)(the_qq + 2) = DAT_0055dc38;
        link_packet_handler(the_qq, 0);
        clear_icon_bar();
        page_flags = 0x10;
        page_event = 3;
    }
}
