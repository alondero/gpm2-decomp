// MATCH: exact
// Oracle function at virtual address 0x00523290.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
__declspec(dllimport) int __stdcall ModifyMenuA(int, int, int, int, int);

void rename_options_menu()
{
    int menu_8;
    int mm;
    int text;

    menu_8 = GetSystemMenu(main_window, 0);
    LoadStringA(app_instance, 0x2523, text_buffer, 0xff);
    text = (int)text_buffer;
    ModifyMenuA(mm, 7, 0x401, 0, text);
}
