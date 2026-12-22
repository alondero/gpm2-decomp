// MATCH: exact
// Oracle function at virtual address 0x00446d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446d90(int param_1)
{
    struct {
        int text;
        int local_10;
        int iVar3;
        int iVar2;
    } s;

    s.iVar2 = DAT_006e8eec + 0xbe;
    s.iVar3 = DAT_006be744 + 0x37;
    FUN_0044af20(s.iVar2, s.iVar3, 0x10d, 0xaa, 0);
    DAT_006dd4f8 = 0xdc;
    for (s.local_10 = 0; s.local_10 < 7; s.local_10 = s.local_10 + 1) {
        LoadStringA(DAT_006f7348, DAT_0069c994 * 7 + s.local_10 + 7, &DAT_006dace0, 0xff);
        s.text = (int)&DAT_006dace0;
        FUN_004039a0(s.text, s.iVar2 + 5, s.local_10 * 0x10 + s.iVar3 + 3, 0);
    }
    if (param_1 != 0) {
        FUN_0044d6a0(s.iVar2, s.iVar3, 0x10d, 0xaa);
    }
}
