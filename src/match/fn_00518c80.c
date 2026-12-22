// MATCH: exact
// Oracle function at virtual address 0x00518c80.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069ec0e[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
void FUN_004421c0();
void FUN_0044d760();
void FUN_004b3530();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00518c80()
{
    struct {
        int body;
        int title;
    } s;

    if (((unsigned char *)&DAT_0069ec0e[player_team * 926])[0] >= 2) {
        LoadStringA(app_instance, 0x1d9c, title_buffer, 0xff);
        s.title = (int)title_buffer;
        LoadStringA(app_instance, 0x1d9e, text_buffer, 0xff);
        s.body = (int)text_buffer;
        FUN_0044d760(main_window, s.body, s.title, 0);
    } else {
        FUN_004b3530(3, 0);
        DAT_00645d02 = 7;
        DAT_0069c994 = player_team;
        FUN_004421c0();
    }
}
