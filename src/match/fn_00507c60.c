// MATCH: exact
// Oracle function at virtual address 0x00507c60.

extern char text_buffer[];
extern char ui_mode;
extern int app_instance;
int show_notice();
void FUN_0050a6f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_waiting_notice()
{
    int pp;
    int text;

    pp = ui_mode;
    ui_mode = 0xb;
    LoadStringA(app_instance, 0x3b58, text_buffer, 0xff);
    text = (int)text_buffer;
    show_notice(text, 1, 0);
    FUN_0050a6f0();
    ui_mode = pp;
}
