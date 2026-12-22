// MATCH: exact
// Oracle function at virtual address 0x00523150.

extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
extern int DAT_0071c338;
__declspec(dllimport) int __stdcall GetSystemMenu(int window, int revert);
__declspec(dllimport) int __stdcall InsertMenuA(int menu, int position, int flags, int id, int value);
__declspec(dllimport) int __stdcall LoadMenuA(int instance, int name);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void FUN_00523150(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    pp = GetSystemMenu(main_window, 1);
    pp = GetSystemMenu(main_window, 0);
    InsertMenuA(pp, 6, 0xc00, 0, (int)&DAT_0071c338);
    mm = LoadMenuA(app_instance, 0x84);
    LoadStringA(app_instance, 0x2524, (char *)text_buffer, 0xff);
    jj = (int)text_buffer;
    InsertMenuA(pp, 6, 0x410, mm, jj);
    mm = LoadMenuA(app_instance, 0x81);
    LoadStringA(app_instance, 0x2523, (char *)text_buffer, 0xff);
    gg = (int)text_buffer;
    InsertMenuA(pp, 6, 0x410, mm, gg);
    mm = LoadMenuA(app_instance, 0x83);
    LoadStringA(app_instance, 0x2522, (char *)text_buffer, 0xff);
    ww = (int)text_buffer;
    InsertMenuA(pp, 6, 0x410, mm, ww);
}
