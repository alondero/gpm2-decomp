// MATCH: exact
// Oracle function at virtual address 0x00509ad0.

extern int DAT_0057b2d6;
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void FUN_00509ad0(int lparam)
{
    int wparam;

    wparam = SendMessageA(DAT_0057b2d6, 0x180, 0, lparam);
    SendMessageA(DAT_0057b2d6, 0x186, wparam, 0);
}
