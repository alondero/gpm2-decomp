// MATCH: exact
// Oracle function at virtual address 0x00538a50.

extern int link_window;
extern int DAT_006be6fc;
int FUN_00538a90();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int FUN_00538a50()
{
    int pp;
    int mm;

    mm = (int)FUN_00538a90;
    pp = DialogBoxParamA(DAT_006be6fc, 0x8c, link_window, mm, 0);
    return pp;
}
