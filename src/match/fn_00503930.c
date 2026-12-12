// MATCH: exact
// Oracle function at virtual address 0x00503930. Workflow: docs/MATCHING.md

struct rect16 {
    int left;
    int top;
    int right;
    int bottom;
};

__declspec(dllimport) int __stdcall GetClientRect(int,struct rect16 *);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall SetWindowPos(int,int,int,int,int,int,int);

void FUN_00503930(int param_1,int param_2)
{
    struct rect16 aa;
    struct rect16 bb;

    GetClientRect(param_2,&aa);
    GetClientRect(param_1,&bb);
    bb.bottom += GetSystemMetrics(8) * 2;
    bb.bottom += GetSystemMetrics(4);
    bb.right += GetSystemMetrics(7) * 2;
    GetClientRect(GetDesktopWindow(),&aa);
    SetWindowPos(param_1,0,(aa.right - bb.right) / 2,(aa.bottom - bb.bottom) / 3,0,0,1);
}
