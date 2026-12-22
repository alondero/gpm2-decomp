// MATCH: exact
// Oracle function at virtual address 0x00407840.

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
extern int main_window;
extern int DAT_00715060;
extern int DAT_00715068;

void FUN_00407840(int slot)
{
    if (SetTimer(main_window, 1, (&DAT_00715068)[slot], 0) != 0) {
        DAT_00715060 = 1;
    }
    else {
        (&DAT_00715068)[slot] = 0;
        DAT_00715060 = 0;
    }
}
