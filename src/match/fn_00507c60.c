// MATCH: exact
// Oracle function at virtual address 0x00507c60.

extern char text_buffer[];
extern char ui_mode;
extern int app_instance;
int show_notice();
void stop_notice_timer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_waiting_notice()
{
    int this_ui_mode;
    int text;

    this_ui_mode = ui_mode;
    ui_mode = 0xb;
    LoadStringA(app_instance, 0x3b58, text_buffer, 0xff);
    text = (int)text_buffer;
    show_notice(text, 1, 0);
    stop_notice_timer();
    ui_mode = this_ui_mode;
}
