// MATCH: exact
// Oracle function at virtual address 0x00523150.

extern unsigned char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071c338;
__declspec(dllimport) int __stdcall GetSystemMenu(int window, int revert);
__declspec(dllimport) int __stdcall InsertMenuA(int menu, int position, int flags, int id, int value);
__declspec(dllimport) int __stdcall LoadMenuA(int instance, int name);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void FUN_00523150(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    pp = GetSystemMenu(DAT_006e932c, 1);
    pp = GetSystemMenu(DAT_006e932c, 0);
    InsertMenuA(pp, 6, 0xc00, 0, (int)&DAT_0071c338);
    mm = LoadMenuA(DAT_006f7348, 0x84);
    LoadStringA(DAT_006f7348, 0x2524, (char *)DAT_006dace0, 0xff);
    jj = (int)DAT_006dace0;
    InsertMenuA(pp, 6, 0x410, mm, jj);
    mm = LoadMenuA(DAT_006f7348, 0x81);
    LoadStringA(DAT_006f7348, 0x2523, (char *)DAT_006dace0, 0xff);
    gg = (int)DAT_006dace0;
    InsertMenuA(pp, 6, 0x410, mm, gg);
    mm = LoadMenuA(DAT_006f7348, 0x83);
    LoadStringA(DAT_006f7348, 0x2522, (char *)DAT_006dace0, 0xff);
    ww = (int)DAT_006dace0;
    InsertMenuA(pp, 6, 0x410, mm, ww);
}
