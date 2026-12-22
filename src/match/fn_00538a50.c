// MATCH: exact
// Oracle function at virtual address 0x00538a50.

extern int link_window;
extern int class_instance;
int FUN_00538a90();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int FUN_00538a50()
{
    int result_a;
    int mm;

    mm = (int)FUN_00538a90;
    result_a = DialogBoxParamA(class_instance, 0x8c, link_window, mm, 0);
    return result_a;
}
