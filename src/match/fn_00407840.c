// MATCH: exact
// Oracle function at virtual address 0x00407840.

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
extern int main_window;
extern int DAT_00715060;
extern int DAT_00715068;

void FUN_00407840(int param_1)
{
    if (SetTimer(main_window, 1, (&DAT_00715068)[param_1], 0) != 0) {
        DAT_00715060 = 1;
    }
    else {
        (&DAT_00715068)[param_1] = 0;
        DAT_00715060 = 0;
    }
}
