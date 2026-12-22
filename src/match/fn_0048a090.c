// MATCH: exact
// Oracle function at virtual address 0x0048a090.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

extern int unused_0;
extern int DAT_00638ba8;
extern short DAT_00638bb0[];
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0066d189;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_00680f90;
extern unsigned char DAT_006907e0;
int FUN_0051f4e0(int param_1, int param_2);
int memset();

void FUN_0048a090(unsigned char param_1)
{
    int qq;
    int dd;
    int tt;
    int gg;
    unsigned int ww;
    int jj;
    int mm;
    int pp;

    mm = 0;
    jj = 0;
    gg = (int)*(short *)((unsigned int)param_1 * 0x606 + 0x24 + DAT_00638ba8);
    tt = (int)*(short *)((unsigned int)param_1 * 0x606 + 0x22 + DAT_00638ba8);
    ww = (unsigned int)*(unsigned char *)((unsigned int)param_1 * 0x606 + 0x26 + DAT_00638ba8);
    pp = 0x82;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -4 + DAT_00638ba8) = DAT_00638bb0[pp];
    pp = pp + 1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 + DAT_00638ba8) = DAT_00638bb0[pp];
    pp = pp + 1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -2 + DAT_00638ba8) = DAT_00638bb0[pp];
    pp = pp + 1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -10 + DAT_00638ba8) = DAT_00638bb0[pp];
    pp = pp + 1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x66 + DAT_00638ba8) = DAT_00638bb0[pp];
    pp = pp + 1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x62 + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x66 + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -6 + DAT_00638ba8) = 0x85;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x1a + DAT_00638ba8) = 0;
    for (dd = 0; dd < 4; dd = dd + 1) {
        if ((&DAT_0066d189)[dd] == 0) {
            *(unsigned char *)((unsigned int)param_1 * 0x606 + dd - -0x5e + DAT_00638ba8) = 0xff;
        }
        else {
            *(unsigned char *)((unsigned int)param_1 * 0x606 + dd - -0x5e + DAT_00638ba8) =
                (&DAT_0066d189)[dd];
        }
    }
    FUN_0051f4e0(param_1, 0);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e8 + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e6 + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e8 + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e4 + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e6 + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e2 + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4e4 + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f0 + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4ee + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f0 + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4ec + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4ee + DAT_00638ba8);
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4ea + DAT_00638ba8) =
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4ec + DAT_00638ba8);
    *(unsigned short *)(&DAT_00651256 + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_00651258 + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_0065125a + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_0065125c + (unsigned int)param_1 * 0xe) = 0;
    if ((DAT_0066dc37 == 2) && (*(short *)((unsigned int)param_1 * 0x606 - -0x4fc + DAT_00638ba8) != 9999)
        ) {
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f4 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4fc + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f6 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4fe + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f8 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x500 + DAT_00638ba8);
    }
    else {
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f8 + DAT_00638ba8) = 9999;
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f6 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f8 + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f4 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f6 + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f2 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x4f4 + DAT_00638ba8);
    }
    for (qq = 0; qq < 6; qq = qq + 1) {
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8) =
            *(unsigned short *)(&DAT_00680f90 + gg * 0x24 + qq * 2 + ww * 0xc);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x52 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8) =
            *(unsigned short *)(&DAT_006907e0 + gg * 0x24 + qq * 2 + ww * 0xc);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x46 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8);
    }
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0xc + DAT_00638ba8) = (unsigned short)param_1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x10 + DAT_00638ba8) = (unsigned short)param_1;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x12 + DAT_00638ba8) = 0xffff;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x2c + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x28 + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x80 + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x6c + DAT_00638ba8) = 0;
    *(unsigned short *)((unsigned int)param_1 * 0x606 - -0x7c + DAT_00638ba8) = 0;
    memset((void *)((unsigned int)param_1 * 0x606 + DAT_00638ba8 + 0x82), 0, 0xdc);
    memset((void *)((unsigned int)param_1 * 0x606 + DAT_00638ba8 + 0x2b2), 0, 0xdc);
}
