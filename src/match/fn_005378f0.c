// MATCH: exact
// Oracle function at virtual address 0x005378f0. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall GetWindowLongA(int,int);
__declspec(dllimport) int __stdcall SetWindowLongA(int,int,int);
__declspec(dllimport) int __stdcall RedrawWindow(int,int,int,int);

void FUN_005378f0(int param_1)
{
    if ((GetWindowLongA(param_1,-0x10) & 0x80000) != 0) {
    } else {
        SetWindowLongA(param_1,-0x10,GetWindowLongA(param_1,-0x10) + 0x80000);
        RedrawWindow(param_1,0,0,0x401);
    }
}
