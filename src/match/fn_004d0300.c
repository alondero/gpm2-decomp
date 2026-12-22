// MATCH: exact
// Oracle function at virtual address 0x004d0300.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_0069def6;
extern char DAT_0069eb33;
extern char DAT_0069eb35;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_00719a00;
extern char s_resulcar_edy_007199f0[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004d04d0(void);
int FUN_004d0cc0(void);

void FUN_004d0300(void)
{
    struct {
        char *second;
        char *first;
        int dead14;
        int row;
        int y;
        int dead8;
        int flag;
    } s;

    s.dead8 = 0;
    s.dead14 = 0;
    s.y = 0x8f;
    s.flag = 0;
    FUN_00403460(s_resulcar_edy_007199f0, DAT_006f7344, 0xf00,
        (&DAT_0069eb33)[DAT_006dc7e0 * 0xe78]);
    DAT_0069c994 = 0;
    FUN_0044e0e0(FUN_004d04d0, FUN_004d0cc0, FUN_00407550);
    FUN_0044e240(1, &DAT_00719a00, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (*(int *)(&DAT_0069def6 + (unsigned int)(unsigned char)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20) == 0) {
        s.flag = 1;
    }
    for (s.row = 0; s.row < 3; s.row = s.row + 1) {
        LoadStringA(DAT_006f7348, 0x26e9, &DAT_006dace0, 0xff);
        s.first = &DAT_006dace0;
        FUN_0044e240(s.row, s.first, 0x10e, s.y, 3, 0, 0, 0, 0);
        LoadStringA(DAT_006f7348, 0x26e8, &DAT_006dace0, 0xff);
        s.second = &DAT_006dace0;
        FUN_0044e240(s.row, s.second, 0x10e, s.y + 0x20, 3, 0, 0, 0, 0);
        if (s.flag != 0) {
            FUN_00450010(DAT_0071760c - 1);
        }
        s.y = s.y + 0x48;
    }
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
