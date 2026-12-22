// MATCH: exact
// Oracle function at virtual address 0x0044d760.

extern int DAT_0057b2ee;
extern int DAT_006973d4;
extern int DAT_006e932c;
extern int DAT_00715000;
extern int FUN_0044d8a0();
extern int FUN_00505030();
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);
extern int malloc();
extern int strchr();
extern int strcpy();
extern int strlen();

int FUN_0044d760(int param_1, int param_2, int param_3, int param_4)
{
    int local_4;

    if (DAT_00715000 != 0) {
        SetWindowLongA(DAT_00715000, -4, DAT_006973d4);
        SendMessageA(DAT_00715000, 0x112, 0xf060, 0);
        DAT_00715000 = 0;
    }
    if (DAT_0057b2ee != 0 && ((unsigned short)param_4 & 0xf) == 0) {
        local_4 = malloc(strlen(param_3) + strlen(param_2) + 2);
        strcpy(local_4, param_2);
        strcpy(strchr(local_4, 0) + 1, param_3);
        PostMessageA(DAT_006e932c, 0x46b, 0, local_4);
        return 1;
    }
    else {
        if (((unsigned short)param_4 & 0xf) == 0) {
            FUN_00505030(param_2, param_3);
            return 1;
        }
        else {
            return FUN_0044d8a0(param_1, param_2, param_3, param_4);
        }
    }
}
