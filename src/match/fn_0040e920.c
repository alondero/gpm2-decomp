// MATCH: exact
// Oracle function at virtual address 0x0040e920.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

extern unsigned char DAT_0069c880;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006b4748;
extern unsigned char DAT_006b4757;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071540c;
extern unsigned char DAT_007159a0;
extern unsigned char DAT_007159a4;
extern unsigned char DAT_007159a8;
extern unsigned char DAT_007159ac;
extern unsigned char DAT_007159b0;
extern unsigned int DAT_0071760c;
extern unsigned int _DAT_006ba648;
extern char s_cfghots_edy_00715994[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0040ec50(void);
int FUN_0040ed20(void);
int FUN_0040f100(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);
int memset();

void FUN_0040e920(void)
{
    int ff;
    char *ss;
    char *local_c8;
    unsigned int local_c4 [48];

    ff = 0;
    DAT_0071540c = DAT_006b4757;
    for (; ff < 10; ff = ff + 1) {
        *(unsigned short *)(&DAT_0069c880 + ff * 4) = (unsigned short)(unsigned char)(&DAT_006b4748)[ff];
    }
    FUN_0040ed20();
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_cfghots_edy_00715994, DAT_006dc704, 0x7bc0);
    FUN_0044e0e0(FUN_0040ec50, FUN_0040f100, FUN_00407550);
    FUN_0044e240(10, &DAT_007159a0, 500, 0x199, 0, 0x401b, 0, 3, 0);
    FUN_0044e240(1, &DAT_007159a4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0xb, &DAT_007159a8, 0x1ae, 0x199, 0, 0x72, 0, 5, 0);
    LoadStringA(DAT_006f7348, 0x1d60, &DAT_006dace0, 0xff);
    local_c8 = &DAT_006dace0;
    FUN_0044e240(2, local_c8, 300, 0x172, 4, 0x75, 0xb, 0, 0);
    LoadStringA(DAT_006f7348, 0x1d61, &DAT_006dace0, 0xff);
    ss = &DAT_006dace0;
    FUN_0044e240(3, ss, 0x1ae, 0x172, 4, 100, 0xb, 0, 0);
    FUN_0044e240(6, &DAT_007159ac, 0x1e, 0x172, 1, 0, 0, (((DAT_0071540c == 0) ? -1 : 0) & 0xfffffffe) + 0x5b,
        0x8000);
    for (ff = 0; ff < 3; ff = ff + 1) {
        FUN_0044e800(4, ff * 0xc3 + 0x4b, 0x42, 0x92, 0x118);
    }
    memset(local_c4, 0, 0xc0);
    for (ff = 0; ff < 10; ff = ff + 1) {
        local_c4[ff] = 1;
    }
    _DAT_006ba648 = DAT_0071760c;
    for (ff = 0; ff < 0x2a; ff = ff + 1) {
        FUN_0044e240(5, &DAT_007159b0, (ff / 0xe) * 0xc3 + 0x32, (ff % 0xe) * 0x14 + 0x42, 1, 0, 0
            , ((((&DAT_006ba681)[ff * 2] == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    }
    DAT_0069c994 = 0;
    FUN_0044ead0(0);
}
