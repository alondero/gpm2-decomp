// MATCH: exact
// Oracle function at virtual address 0x004d5ef0.

extern int DAT_0053e458;
extern int main_window;
extern int app_instance;
int FUN_004d5f30();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_004d5ef0()
{
    goto done;
    DAT_0053e458 = (int)FUN_004d5f30;
    DialogBoxParamA(app_instance, "CHEATING", main_window, DAT_0053e458, 0);
done:
    ;
}
