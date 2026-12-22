// MATCH: exact
// Oracle function at virtual address 0x00505210.

extern int chat_edit_box;
extern int chat_send_button;
extern int old_edit_proc;
extern int send_chat_line();
__declspec(dllimport) int __stdcall CallWindowProcA(int, int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int _stricmp();
extern int fclose();
extern int fgets();
extern int fopen();
extern int strlen();

int __stdcall chat_edit_proc(int handle, int message, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int local_1a0;
        int stream;
        char text[200];
        int wparam;
        int local_cc;
        char name[2];
        char local_c6[198];
    } _f;
#pragma pack(pop)

    switch (message) {
    case 0x100:
        if (wparam == 0xd) {
            SendMessageA(chat_send_button, 0xf3, 1, 0);
            send_chat_line();
            SendMessageA(chat_edit_box, 0xb1, 0, -1);
            SendMessageA(chat_send_button, 0xf3, 0, 0);
            return 0;
        }
    default:
        return CallWindowProcA(old_edit_proc, handle, message, wparam, lparam);
    case 0x233:
        _f.wparam = wparam;
        DragQueryFileA(_f.wparam, 0, (int)_f.name, 0xc8);
        _f.local_cc = strlen((int)_f.name) - 4;
        if (_stricmp((int)(&((char *)&_f)[_f.local_cc + 0xd8]), ".txt") == 0 || _stricmp((int)(&((char *)&_f)[_f.local_cc + 0xda]), ".c") == 0) {
            _f.stream = fopen((int)_f.name, "r");
            do {
                _f.local_1a0 = fgets((int)_f.text, 0xc7, _f.stream);
                if (_f.local_1a0 != 0) {
                    SetWindowTextA(chat_edit_box, (int)_f.text);
                    send_chat_line();
                }
            } while (_f.local_1a0 != 0);
            fclose(_f.stream);
        }
        return DragFinish(_f.wparam);
    }
}
