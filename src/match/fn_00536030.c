// MATCH: exact
// Oracle function at virtual address 0x00536030.

extern int connection_window;
extern int dde_instance_handle;
extern unsigned char DAT_0054b9d0[];
extern int DAT_0054cc2c;
extern unsigned char text_buffer[];
extern int app_instance;
void centre_window(int handle, int other_handle);
int master_or_slave_dialog();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);
__declspec(dllimport) int __stdcall MessageBoxA(int handle, char *text, char *title, int flags);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall DialogBoxParamA(int instance, int template, int handle, int proc, int lparam);

int __stdcall machine_name_dialog(int dialog, int message, int wparam, int lparam)
{
    unsigned short len;
    char *error;

    switch (message) {
    case 0x110:
        centre_window(dialog, connection_window);
        return 1;
    case 0x111:
        switch (wparam) {
        case 1:
            *(short *)DAT_0054b9d0 = 0x7f;
            len = SendDlgItemMessageA(dialog, 0x3ed, 0xc4, 0, (int)DAT_0054b9d0);
            DAT_0054b9d0[len] = 0;
            if (DAT_0054b9d0[0] == 0) {
                LoadStringA(app_instance, 0x3e93, (char *)text_buffer, 0xff);
                error = (char *)text_buffer;
                MessageBoxA(dialog, error, "Grand Prix Manager 2", 0x2000);
                break;
            }
            EndDialog(dialog, 0);
            DAT_0054cc2c = (int)master_or_slave_dialog;
            DialogBoxParamA(dde_instance_handle, 0x66, connection_window, DAT_0054cc2c, 0);
            return 1;
        case 2:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    }
    return 0;
}
