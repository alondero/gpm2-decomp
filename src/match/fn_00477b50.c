// MATCH: exact
// Oracle function at virtual address 0x00477b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_00680396;
extern char DAT_0069ec10;
extern unsigned char DAT_006b3d28;
extern int DAT_006be738;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern char DAT_00717e6c;
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00477ce0(void);
int FUN_00477dc0(void);

void FUN_00477b50(void)
{
    int pp;
    int mm;
    int jj;
    int ww;

    DAT_006b3d28 = 1;
    (&DAT_0069ec10)[DAT_006dc7e0 * 0xe78]++;
    DAT_00680396 = 0;
    DAT_006dc704 = DAT_006be738;
    FUN_0044e0e0(FUN_00477ce0, FUN_00477dc0, FUN_00407550);
    LoadStringA(DAT_006f7348, 0x19d2, &DAT_006dace0, 0xff);
    pp = (int)&DAT_006dace0;
    FUN_0044e240(0, pp, 0x1e, 0x50, 5, 0x69, 5, 0, 0);
    LoadStringA(DAT_006f7348, 0x19d3, &DAT_006dace0, 0xff);
    mm = (int)&DAT_006dace0;
    FUN_0044e240(1, mm, 0x1e, 0x78, 5, 0x65, 5, 0, 0);
    LoadStringA(DAT_006f7348, 0x19d7, &DAT_006dace0, 0xff);
    jj = (int)&DAT_006dace0;
    FUN_0044e240(2, jj, 0x1e, 0xa0, 5, 0x61, 8, 0, 0);
    LoadStringA(DAT_006f7348, 0x26bc, &DAT_006dace0, 0xff);
    ww = (int)&DAT_006dace0;
    FUN_0044e240(2, ww, 0x1e, 200, 5, 0x61, 1, 0, 0);
    FUN_0044e240(0, &DAT_00717e6c, 0x23a, 0x199, 5, 0x400d, 1, 5, 0);
    FUN_0044ead0(0);
}
