// MATCH: exact
// Oracle function at virtual address 0x005082b0.

extern int DAT_0056c6a8;
extern int link_window;
extern int link_instance;
int FUN_005082f0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_005082b0(int param_1)
{
    int aa;

    DAT_0056c6a8 = param_1;
    aa = (int)FUN_005082f0;
    DialogBoxParamA(link_instance, 0x71, link_window, aa, 0);
}
