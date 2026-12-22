// MATCH: exact
// Oracle function at virtual address 0x00536b90.

extern unsigned char DAT_0054cb90[];
extern unsigned char DAT_0054ccb0[];
extern unsigned char text_buffer[];
extern int app_instance;
extern int DAT_0071cba0;
int strcmp();
int sprintf();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void FUN_00536b90(int handle)
{
    struct frame {
        int text;
        int i;
        char buf[128];
        int result;
    } f;

    SendDlgItemMessageA(handle, 0x3f4, 0x184, 0, 0);
    for (f.i = 0; f.i < 4; f.i++) {
        if (strcmp((char *)DAT_0054cb90, (char *)(DAT_0054ccb0 + f.i * 70)) == 0) {
            continue;
        }
        if (*(char *)(DAT_0054ccb0 + f.i * 70) != 0) {
            LoadStringA(app_instance, 0x3e95, (char *)text_buffer, 0xff);
            f.text = (int)text_buffer;
            sprintf(f.buf, (int)&DAT_0071cba0, DAT_0054ccb0 + f.i * 70, f.text, DAT_0054ccb0 + f.i * 70 + 0x18);
            f.result = SendDlgItemMessageA(handle, 0x3f4, 0x180, 0, (int)f.buf);
        }
    }
}
