// MATCH: exact
// Oracle function at virtual address 0x00523150.

extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
extern int DAT_0071c338;
__declspec(dllimport) int __stdcall GetSystemMenu(int handle, int revert);
__declspec(dllimport) int __stdcall InsertMenuA(int menu, int position, int flags, int id, int value);
__declspec(dllimport) int __stdcall LoadMenuA(int instance, int name);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void add_system_menu(void)
{
    int menu_8;
    int mm;
    int this_text;
    int the_text;
    int text;

    menu_8 = GetSystemMenu(main_window, 1);
    menu_8 = GetSystemMenu(main_window, 0);
    InsertMenuA(menu_8, 6, 0xc00, 0, (int)&DAT_0071c338);
    mm = LoadMenuA(app_instance, 0x84);
    LoadStringA(app_instance, 0x2524, (char *)text_buffer, 0xff);
    this_text = (int)text_buffer;
    InsertMenuA(menu_8, 6, 0x410, mm, this_text);
    mm = LoadMenuA(app_instance, 0x81);
    LoadStringA(app_instance, 0x2523, (char *)text_buffer, 0xff);
    text = (int)text_buffer;
    InsertMenuA(menu_8, 6, 0x410, mm, text);
    mm = LoadMenuA(app_instance, 0x83);
    LoadStringA(app_instance, 0x2522, (char *)text_buffer, 0xff);
    the_text = (int)text_buffer;
    InsertMenuA(menu_8, 6, 0x410, mm, the_text);
}
