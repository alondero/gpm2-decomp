// MATCH: exact
// Oracle function at virtual address 0x00530970.

extern char text_buffer[];
extern int app_instance;
void send_own_team();
void open_notice();
void load_race_pictures();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void wait_for_race()
{
    int text;

    LoadStringA(app_instance, 0x3b21, (int)text_buffer, 0xff);
    text = (int)text_buffer;
    open_notice(text, 1, 0);
    send_own_team();
    load_race_pictures();
}
