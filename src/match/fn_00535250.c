// MATCH: exact
// Oracle function at virtual address 0x00535250.

extern int chat_list_window;
extern int chat_type_window;
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);

int resize_chat_windows(int param_1, int param_2, int param_3, int param_4)
{
    MoveWindow(chat_type_window, 0, 0, param_4 & 0xffff, (int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1, 1);
    MoveWindow(chat_list_window, 0, (int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1, param_4 & 0xffff, (int)(unsigned short)((unsigned int)param_4 >> 0x10) >> 1, 1);
    return 0;
}
