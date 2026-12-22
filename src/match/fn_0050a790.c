// MATCH: exact
// Oracle function at virtual address 0x0050a790.

extern char DAT_0071be68[];
extern char DAT_0071be6c[];
int FUN_0050a740();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, int, int, int, int, int, int, int, int, int, int);

void FUN_0050a790(int param_1)
{
    int pp;

    pp = FUN_0050a740();
    if (pp != 0) {
        CreateWindowExA(0, "myedit", 0, 0x50800084, 0, 0, 0x80000000, 0x80000000, param_1, 0, GetWindowLongA(param_1, -6), 0);
        return;
    } else {
        CreateWindowExA(0, DAT_0071be6c, DAT_0071be68, 0x50800080, 0, 0, 5, 5, param_1, 0, GetWindowLongA(param_1, -6), 0);
        return;
    }
}
