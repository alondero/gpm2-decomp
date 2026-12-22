// MATCH: exact
// Oracle function at virtual address 0x00536030.

extern int DAT_005424ec;
extern int DAT_005488f8;
extern unsigned char DAT_0054b9d0[];
extern int DAT_0054cc2c;
extern unsigned char DAT_006dace0[];
extern int DAT_006f7348;
void FUN_00503930(int dialog, int parent);
int FUN_005361a0();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int dialog, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int length);
__declspec(dllimport) int __stdcall MessageBoxA(int window, char *text, char *title, int type);
__declspec(dllimport) int __stdcall EndDialog(int dialog, int result);
__declspec(dllimport) int __stdcall DialogBoxParamA(int instance, int template, int parent, int proc, int param);

int __stdcall FUN_00536030(int dialog, int message, int wparam, int lparam)
{
    unsigned short len;
    char *error;

    switch (message) {
    case 0x110:
        FUN_00503930(dialog, DAT_005424ec);
        return 1;
    case 0x111:
        switch (wparam) {
        case 1:
            *(short *)DAT_0054b9d0 = 0x7f;
            len = SendDlgItemMessageA(dialog, 0x3ed, 0xc4, 0, (int)DAT_0054b9d0);
            DAT_0054b9d0[len] = 0;
            if (DAT_0054b9d0[0] == 0) {
                LoadStringA(DAT_006f7348, 0x3e93, (char *)DAT_006dace0, 0xff);
                error = (char *)DAT_006dace0;
                MessageBoxA(dialog, error, "Grand Prix Manager 2", 0x2000);
                break;
            }
            EndDialog(dialog, 0);
            DAT_0054cc2c = (int)FUN_005361a0;
            DialogBoxParamA(DAT_005488f8, 0x66, DAT_005424ec, DAT_0054cc2c, 0);
            return 1;
        case 2:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    }
    return 0;
}
