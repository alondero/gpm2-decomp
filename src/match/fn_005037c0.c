// MATCH: exact
// Oracle function at virtual address 0x005037c0. Workflow: docs/MATCHING.md

extern int DAT_0054e6c0;
extern int DAT_006e932c;
extern int DAT_0071b828;
void FUN_00503930(int parent,int dialog);
unsigned int strlen(char *text);
int strcat(char *dest,char *src);
__declspec(dllimport) int __stdcall GetDlgItem(int dialog,int item);
__declspec(dllimport) int __stdcall SetWindowTextA(int window,char *text);
__declspec(dllimport) int __stdcall GetWindowTextA(int window,char *text,int length);
__declspec(dllimport) int __stdcall EndDialog(int dialog,int result);
__declspec(dllimport) int __stdcall GetDC(int window);
__declspec(dllimport) int __stdcall ReleaseDC(int window,int dc);

int __stdcall FUN_005037c0(int dialog,int message,int wparam,int lparam)
{
    int dc;

    switch (message) {
    case 0x110:
        FUN_00503930(dialog,DAT_006e932c);
        SetWindowTextA(GetDlgItem(dialog,0x3e8),(char *)&DAT_0054e6c0 + 0x34);
        return 1;
    case 0xf:
        dc = GetDC(dialog);
        ReleaseDC(dialog,dc);
        return 0;
    case 0x111:
        switch (wparam) {
        case 1:
            GetWindowTextA(GetDlgItem(dialog,0x3e8),(char *)&DAT_0054e6c0 + 0x34,0xc8);
            if (strlen((char *)&DAT_0054e6c0 + 0x34) > 1 && ((char *)&DAT_0054e6c0)[strlen((char *)&DAT_0054e6c0 + 0x34) + 0x33] != 0x5c) {
                strcat((char *)&DAT_0054e6c0 + 0x34,(char *)&DAT_0071b828);
            }
        case 2:
            EndDialog(dialog,1);
            return 1;
        }
        break;
    }
    return 0;
}
