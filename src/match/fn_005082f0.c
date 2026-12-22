// MATCH: exact
// Oracle function at virtual address 0x005082f0.

extern int DAT_0056c6a0;
extern int DAT_0056c6a4;
extern int DAT_0056c6a8;
extern int DAT_0057b2ce;
extern int main_window;
void centre_window(int handle, int other_handle);
int send_packet();
__declspec(dllimport) int __stdcall SetWindowTextA(int handle, int text);
__declspec(dllimport) int __stdcall ShowWindow(int handle, int mode);
__declspec(dllimport) int __stdcall SetTimer(int handle, int id, int delay, int proc);
__declspec(dllimport) int __stdcall BeginPaint(int handle, int *paint);
__declspec(dllimport) int __stdcall GetClientRect(int handle, int *rect);
__declspec(dllimport) int __stdcall EndPaint(int handle, int *paint);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall KillTimer(int handle, int id);

int __stdcall FUN_005082f0(int dialog, unsigned int message, int wparam, int lparam)
{
    struct frame {
        int rect[4];
        int hdc;
        int paint[16];
    } f;

    switch (message) {
    case 0x110:
        DAT_0056c6a0 = dialog;
        centre_window(dialog, main_window);
        SetWindowTextA(dialog, DAT_0057b2ce);
        ShowWindow(dialog, 5);
        DAT_0056c6a4 = SetTimer(dialog, 1, 0x7d0, 0);
        return 1;
    case 0x113:
        send_packet(9, 0, 0, 0, DAT_0056c6a8);
        return 1;
    case 0xf:
        f.hdc = BeginPaint(dialog, f.paint);
        GetClientRect(dialog, f.rect);
        EndPaint(dialog, f.paint);
        return 1;
        break;
    case 0x204:
        EndDialog(dialog, 0);
        return 1;
    case 0x10:
        DAT_0056c6a0 = 0;
        KillTimer(dialog, DAT_0056c6a4);
        return 1;
    default:
        return 0;
    case 0x44: ;
    }
}
