// MATCH: exact
// Oracle function at virtual address 0x004df870.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_0069c994;
extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern int DAT_0069cf08;
extern unsigned char DAT_0069f2a4;
extern char DAT_006b4794;
extern char DAT_006b47f4;
extern char DAT_006b4884;
extern char DAT_006b4914;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern char DAT_006f7390;
extern char DAT_00715f80;
extern short DAT_00716120;
extern char DAT_0071a910;
extern char DAT_0071a914;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern char s__s__s_0071a908[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411bf0(unsigned char *param_1);
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned char * FUN_004c9950(int param_1, int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void FUN_004df870(void)
{
    char *ss;
    char *cc;
    char *vv;
    char *ff;
    char *ii;
    char *bbb;
    char *ll;
    char *eee;
    char *hhh;
    char *oo;
    char *kkk;
    char *rr;
    char *bb;
    char *uu;
    char *ee;
    char *xx;
    char *hh;
    char *aaa;
    char *kk;
    char *ddd;
    char *ggg;
    char *nn;
    int jjj;
    char qq[92];
    UINT aa;
    int tt;
    int dd;
    int ww;
    unsigned int gg;
    unsigned int jj;
    char ccc[92];
    unsigned int mm;
    unsigned int fff;
    unsigned int iii;
    unsigned int pp;

    jjj = 0;
    jj = 0x43;
    pp = 0x5a;
    iii = 0x118;
    fff = 0x19a;
    if (DAT_0069c994 == 3) {
        FUN_0040bd30(0x6a);
    }
    else {
        FUN_0040bd30(0x30);
    }
    DAT_006dd4f8 = 0xb;
    if (DAT_0069c994 == 3) {
        LoadStringA(DAT_006f7348, (unsigned int)DAT_0069f2a4, &DAT_006e8a00, 0xff);
        nn = &DAT_006e8a00;
        strcpy(qq, nn);
        FUN_00411bf0(qq);
        LoadStringA(DAT_006f7348, 0x3b82, &DAT_006dace0, 0xff);
        ggg = &DAT_006dace0;
        sprintf(ccc, s__s__s_0071a908, ggg, qq);
    }
    else {
        LoadStringA(DAT_006f7348, 0x104a, &DAT_006dace0, 0xff);
        ddd = &DAT_006dace0;
        sprintf(ccc, ddd, (int)DAT_00716120);
    }
    LoadStringA(DAT_006f7348, 0x3b3a, &DAT_006dace0, 0xff);
    kk = &DAT_006dace0;
    FUN_004e4810(kk, ccc, 0x2d, 0x38);
    if (DAT_0069c994 != 3) {
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x104b, &DAT_006dace0, 0xff);
        aaa = &DAT_006dace0;
        FUN_004039a0(aaa, pp, 0x4f, 0);
        LoadStringA(DAT_006f7348, 0x104c, &DAT_006dace0, 0xff);
        hh = &DAT_006dace0;
        FUN_004039a0(hh, iii, 0x4f, 0);
    }
    if (DAT_0069c994 == 0) {
        tt = 0x5f;
        for (jjj = 0; jjj <= 7; jjj = jjj + 1) {
            if (((jjj != 0x10) && (jjj != 0x12)) && (jjj != 10)) {
                dd = 1 << (jjj + 9);
                DAT_006dd4f8 = 0xb;
                FUN_004039a0((&PTR_s_Electrical_System_0071d330)[jjj], pp, tt, 0);
                if ((*(char *)((int)&DAT_0069ced4 + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(DAT_006f7348, 0x104d, &DAT_006dace0, 0xff);
                    xx = &DAT_006dace0;
                    FUN_004039a0(xx, iii, tt, 0);
                }
                else if ((unsigned char)(&DAT_00715f80)[jjj] - 1 ==
                    (int)*(char *)((int)&DAT_0069ced4 + jjj)) {
                    LoadStringA(DAT_006f7348, 0x104e, &DAT_006dace0, 0xff);
                    ee = &DAT_006dace0;
                    FUN_004039a0(ee, iii, tt, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a910,
                        FUN_0045b630(0, 0, jjj, (int)*(char *)((int)&DAT_0069ced4 + jjj), &aa));
                    FUN_004039a0(ccc, iii, tt, 0);
                }
                DAT_006dd4f8 = 0xdc;
                if (((DAT_0069cf08 | 0) & dd) != 0) {
                    LoadStringA(DAT_006f7348, 0x104f, &DAT_006dace0, 0xff);
                    uu = &DAT_006dace0;
                    FUN_004039a0(uu, fff, tt, 0);
                }

                FUN_0045b630((int)DAT_006dc7e0, 0, jjj, 0, &ww);
                if ((unsigned char)(&DAT_00715f80)[jjj] - 1 == ww) {
                    ww = FUN_004c9950((int)DAT_006dc7e0, jjj);
                }
                if (*(char *)((int)&DAT_0069ced4 + jjj) < ww) {
                    FUN_004091c0(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                else {
                    FUN_004091c0(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                tt = tt + 0x10;
            }
        }
    }
    else if (DAT_0069c994 == 2) {
        LoadStringA(DAT_006f7348, 0x1050, &DAT_006dace0, 0xff);
        bb = &DAT_006dace0;
        FUN_004039a0(bb, pp, 0x5f, 0);
        LoadStringA(DAT_006f7348, 0x1051, &DAT_006dace0, 0xff);
        rr = &DAT_006dace0;
        sprintf(ccc, rr, (int)DAT_0069ced0 / 10, (int)DAT_0069ced0 % 10,
            (int)DAT_0069ced2 / 10, (int)DAT_0069ced2 % 10);
        FUN_004039a0(ccc, iii, 0x5f, 0);
        LoadStringA(DAT_006f7348, 0x1052, &DAT_006dace0, 0xff);
        kkk = &DAT_006dace0;
        FUN_004039a0(kkk, pp, 0x6e, 0);
        LoadStringA(DAT_006f7348, 0x1053, &DAT_006dace0, 0xff);
        oo = &DAT_006dace0;
        sprintf(ccc, oo, (int)DAT_0069cefa);
        FUN_004039a0(ccc, iii, 0x6e, 0);
        DAT_006dd4f8 = 0xdc;
        if ((DAT_0069cf08 & 0x10000000) != 0) {
            LoadStringA(DAT_006f7348, 0x104f, &DAT_006dace0, 0xff);
            hhh = &DAT_006dace0;
            FUN_004039a0(hhh, fff, 0x6f, 0);
        }
        if ((DAT_0069cf08 & 0x20000000) != 0) {
            LoadStringA(DAT_006f7348, 0x104f, &DAT_006dace0, 0xff);
            eee = &DAT_006dace0;
            FUN_004039a0(eee, fff, 0x5f, 0);
        }
        if (((*(short *)(&DAT_006b47f4 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa) ||
            (*(short *)(&DAT_006b4884 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa)) ||
            (*(short *)(&DAT_006b4914 + DAT_006dc7e0 * 0x1b0) < DAT_0069cefa)) {
            FUN_004091c0(2, jj, 0x6d, 0x14, 0x14, &DAT_006f7390);
        }
        else {
            FUN_004091c0(3, jj, 0x6d, 0x14, 0x14, &DAT_006f7390);
        }
        FUN_004091c0(3, jj, 0x5d, 0x14, 0x14, &DAT_006f7390);
        tt = 0x7f;
        for (jjj = 0; jjj < 9; jjj = jjj + 1) {
            DAT_006dd4f8 = 0xb;
            mm = (unsigned int)DAT_0069cefc & (1 << jjj);
            gg = (unsigned int)((DAT_0069cf08 & 1 << jjj) != 0);
            FUN_004039a0((&PTR_s_Active_Suspension_0071e6f8)[jjj], pp, tt, 0);
            if (mm != 0) {
                LoadStringA(DAT_006f7348, 0x1054, &DAT_006dace0, 0xff);
                ll = &DAT_006dace0;
                FUN_004039a0(ll, iii, tt, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x1055, &DAT_006dace0, 0xff);
                bbb = &DAT_006dace0;
                FUN_004039a0(bbb, iii, tt, 0);
            }
            DAT_006dd4f8 = 0xdc;
            if (gg != 0) {
                LoadStringA(DAT_006f7348, 0x104f, &DAT_006dace0, 0xff);
                ii = &DAT_006dace0;
                FUN_004039a0(ii, fff, tt, 0);
            }
            if (((1 << jjj & (unsigned int)*(unsigned short *)(&DAT_006b4794 + DAT_006dc7e0 * 0x1b0))
                != 0) && (mm != 0)) {
                FUN_004091c0(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
            }
            else {
                FUN_004091c0(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
            }
            tt = tt + 0x10;
        }
    }
    else if (DAT_0069c994 == 1) {
        tt = 0x5f;
        for (jjj = 0xb; jjj < 0x13; jjj = jjj + 1) {
            if ((jjj != 0x12) && (jjj != 0x10)) {
                dd = 1 << (jjj + 9);
                DAT_006dd4f8 = 0xb;
                FUN_004039a0((&PTR_s_Electrical_System_0071d330)[jjj], pp, tt, 0);
                if ((*(char *)((int)&DAT_0069ced4 + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(DAT_006f7348, 0x1054, &DAT_006dace0, 0xff);
                    ff = &DAT_006dace0;
                    FUN_004039a0(ff, iii, tt, 0);
                }
                else if ((unsigned char)(&DAT_00715f80)[jjj] - 1 ==
                    (int)*(char *)((int)&DAT_0069ced4 + jjj)) {
                    LoadStringA(DAT_006f7348, 0x1056, &DAT_006dace0, 0xff);
                    vv = &DAT_006dace0;
                    FUN_004039a0(vv, iii, tt, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a914,
                        FUN_0045b630(0, 0, jjj, (int)*(char *)((int)&DAT_0069ced4 + jjj), &aa));
                    FUN_00411bf0(ccc);
                    FUN_004039a0(ccc, iii, tt, 0);
                }
                DAT_006dd4f8 = 0xdc;
                if (((DAT_0069cf08 | 0) & dd) != 0) {
                    LoadStringA(DAT_006f7348, 0x104f, &DAT_006dace0, 0xff);
                    cc = &DAT_006dace0;
                    FUN_004039a0(cc, fff, tt, 0);
                }

                FUN_0045b630((int)DAT_006dc7e0, 0, jjj, 0, &ww);
                if ((unsigned char)(&DAT_00715f80)[jjj] - 1 == ww) {
                    ww = FUN_004c9950((int)DAT_006dc7e0, jjj);
                }
                if (*(char *)((int)&DAT_0069ced4 + jjj) < ww) {
                    FUN_004091c0(2, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                else {
                    FUN_004091c0(3, jj, tt - 2, 0x14, 0x14, &DAT_006f7390);
                }
                tt = tt + 0x10;
            }
        }
    }
    else if (DAT_0069c994 == 3) {
        tt = 0x5f;
        aa = (DAT_0069f2a4 - 1) * 7 + 7;
        DAT_006dd4f8 = 0xdc;
        for (jjj = 0; jjj < 7; jjj = jjj + 1) {
            LoadStringA(DAT_006f7348, aa, &DAT_006dace0, 0xff);
            ss = &DAT_006dace0;
            FUN_004039a0(ss, 0x3c, tt, 0);
            aa = aa + 1;
            tt = tt + 0x10;
        }
    }
}
