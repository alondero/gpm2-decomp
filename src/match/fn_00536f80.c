// MATCH: exact
// Oracle function at virtual address 0x00536f80.

extern int DAT_0054cca4;
extern int DAT_0054ba50;
extern int DAT_0071c8e4;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int __stdcall DdeDisconnect(int);
__declspec(dllimport) int __stdcall EndDialog(int dialog, int result);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int dialog, int item, int message, int wparam, int lparam);
int FUN_00534c60();
void FUN_00535380();
void FUN_00534e40();

int __stdcall FUN_00536f80(int dialog, int message, int wparam, int lparam)
{
    int len;
    int ptr;

    switch (message) {
    case 0x111:
        switch (wparam) {
        case 0x3ef:
            DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054cca4, 1, 0x8040, -1, 0);
            DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054ba50, 1, 0x8040, -1, 0);
            DdeDisconnect(DAT_0071c8e4);
            EndDialog(dialog, 0);
            return 1;
        case 0x3ec:
            len = SendDlgItemMessageA(dialog, 0x3ed, 0xe, 0, 0) + 1;
            if (FUN_00534c60(&ptr, len) == 0) {
                SendDlgItemMessageA(dialog, 0x3ed, 0xd, len, ptr);
                FUN_00535380(0, ptr, len);
                FUN_00534e40(&ptr);
            }
            return 1;
        case 2:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    }
    return 0;
}
