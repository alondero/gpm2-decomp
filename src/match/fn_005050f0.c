// MATCH: exact
// Oracle function at virtual address 0x005050f0.

extern int link_instance;
extern int DAT_0057b2ce;
extern int chat_window;
extern int DAT_0057b2da;
extern char text_buffer[];
extern int app_instance;
extern int DAT_0071ba20;
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall InsertMenuA(int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
void __stdcall DragAcceptFiles(int, int);

int create_chat_window(void)
{
    int the_result;
    int y;
    int text_3;
    int h;
    int menu_2;
    int i;
    int j;

    j = 10;
    y = 10;
    i = 0x12c;
    h = 0xc8;
    chat_window = CreateWindowExA(0, (int)"ChatClass", DAT_0057b2ce, 0xf0000, j, y, i, h, 0, 0, link_instance, 0);
    menu_2 = GetSystemMenu(chat_window, 0);
    the_result = InsertMenuA(menu_2, 6, 0xc00, 0, (int)&DAT_0071ba20);
    LoadStringA(app_instance, 0x3b89, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    the_result = InsertMenuA(menu_2, 6, 0x400, 1, text_3);
    ShowWindow(chat_window, 5);
    DragAcceptFiles(DAT_0057b2da, 1);
    return chat_window;
}
