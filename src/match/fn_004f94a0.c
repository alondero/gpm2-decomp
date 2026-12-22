// MATCH: exact
// Oracle function at virtual address 0x004f94a0.

extern int main_window;
extern int DAT_0058aa14;
extern int debug_window;
int FUN_004f94f0();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_004f94a0()
{
    int pp;

    pp = GetWindowLongA(main_window, -6);
    DAT_0058aa14 = (int)FUN_004f94f0;
    DialogBoxParamA(pp, 0x6f, debug_window, DAT_0058aa14, 0);
}
