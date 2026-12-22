// MATCH: exact
// Oracle function at virtual address 0x004203c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int DAT_0069c994;
extern char DAT_0069d240;
extern char DAT_0069d241;
extern char DAT_0069d244;
extern char DAT_0069d248;
extern char DAT_0069d24e;
extern char DAT_0069d250;
extern char DAT_0069d252;
extern unsigned char DAT_0069d254;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb32;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2b5;
extern unsigned char DAT_0069f2d6;
extern unsigned char DAT_0069f2f7;
extern unsigned char DAT_0069f318;
extern char DAT_006ac4e0;
extern char DAT_006ac4e1;
extern char DAT_006ac4e4;
extern char DAT_006ac4e8;
extern char DAT_006ac4ee;
extern char DAT_006ac4f0;
extern char DAT_006ac4f2;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006aceb0;
extern char DAT_006ad150;
extern char DAT_006ad151;
extern char DAT_006ad154;
extern char DAT_006ad158;
extern char DAT_006ad15e;
extern char DAT_006ad160;
extern char DAT_006ad162;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern char DAT_006b3d30;
extern char DAT_006b3d31;
extern char DAT_006b3d34;
extern char DAT_006b3d38;
extern char DAT_006b3d3e;
extern char DAT_006b3d40;
extern char DAT_006b3d42;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern int DAT_006ba6e4;
extern char DAT_006dace0;
extern char DAT_006daf00;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_00715e64;
extern char DAT_00715e68;
extern char DAT_00715e6c;
extern char DAT_00715e70;
extern char DAT_00715e74;
extern char DAT_00715e78;
extern char DAT_00715e7c;
extern char DAT_00715e80;
extern char DAT_00715e84;
extern char DAT_00715e88;
extern char DAT_00715e8c;
extern char DAT_00715e90;
extern char DAT_00715e94;
extern char DAT_00715e98;
extern char DAT_00715e9c;
extern char DAT_00715ea0;
extern char DAT_00715ea4;
extern char DAT_00715ea8;
extern char DAT_00715eac;
extern char DAT_00715eb0;
extern char DAT_00715eb4;
extern char DAT_00715eb8;
extern short DAT_00716120;
extern int DAT_0071760c;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_Very_Low_0071cd88;
extern char s_compicon_edy_00715e54[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00422870(void);
int FUN_00422940(void);
int FUN_00429f90(void);
int FUN_00450010(int param_1);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004203c0(void)
{
    struct {
        char *slot56;
        char *slot55;
        char *slot54;
        char *slot53;
        char *slot52;
        char *slot51;
        char *slot50;
        char *slot49;
        char *slot48;
        char *slot47;
        char *slot46;
        char *slot45;
        char *slot44;
        char *slot43;
        char *slot42;
        char *slot41;
        char *slot40;
        char *slot39;
        char *slot38;
        char *slot37;
        char *slot36;
        char *slot35;
        char *slot34;
        char *slot33;
        char *slot32;
        char *slot31;
        char *slot30;
        char *slot29;
        char *slot28;
        char *slot27;
        char *slot26;
        char *slot25;
        char *slot24;
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } ii;
    int bb;
    int rr;
    unsigned char *ll;
    int oo;
    unsigned char ee [1024];
    int uu;
    int hh;
    unsigned int xx;
    int kk;
    unsigned int nn;
    int aa;
    char qq [160];
    int dd;
    int tt;
    int gg;
    int ww;
    int jj;
    unsigned int mm;
    char pp;

    pp = 0;
    xx = 0x153;
    nn = 0x24;
    gg = xx - nn;
    ww = 0;
    mm = 0x1d0;
    FUN_0040bd30(7);
    FUN_00429f90();
    DAT_006dd4f8 = 0xb;
    bb = 0;
    switch(DAT_006e9328) {
    case 4:
        oo = (int)(char)(&DAT_006b3d31)[DAT_0069c994 * 0x4c];
        break;
    case 5:
        oo = (int)(char)(&DAT_006ac4e1)[DAT_0069c994 * 0x4c];
        break;
    case 6:
        oo = (int)(char)(&DAT_006ad151)[DAT_0069c994 * 0x4c];
        break;
    case 7:
        oo = (int)(char)(&DAT_0069d241)[DAT_0069c994 * 0x4e];
        break;
    }
    if ((oo < 0xd) && ((&DAT_0069eb3b)[oo * 0xe78] != 2)) {
        FUN_00403460(s_compicon_edy_00715e54, ee, 0x400,
            (&DAT_0069eb32)[oo * 0xe78]
            );
        bb = 1;
    }
    if (bb) {
        FUN_004091c0(0, 0x23a, 0x3c, 0x20, 0x20, ee);
    }
    FUN_004091c0(0, 0x104, 0x3c, 0x20, 0x20, &DAT_006daf00);
    LoadStringA(DAT_006f7348, 0x26aa, &DAT_006dace0, 0xff);
    ii.slot0 = &DAT_006dace0;
    FUN_00406de0(ii.slot0, mm, 0xf4, 0, 0xb);
    LoadStringA(DAT_006f7348, 0x26ac, &DAT_006dace0, 0xff);
    ii.slot1 = &DAT_006dace0;
    FUN_00406de0(ii.slot1, mm, 0x105, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2690, &DAT_006dace0, 0xff);
    ii.slot2 = &DAT_006dace0;
    FUN_00406de0(ii.slot2, mm, 0x11f, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
    ii.slot3 = &DAT_006dace0;
    jj = FUN_00406de0(ii.slot3, mm, 0x138, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(DAT_006f7348, 0x26a7, &DAT_006dace0, 0xff);
        ii.slot4 = &DAT_006dace0;
        FUN_00406de0(ii.slot4, jj + 2, 0x138, 0, 100);
        LoadStringA(DAT_006f7348, 0x26a8, &DAT_006dace0, 0xff);
        ii.slot5 = &DAT_006dace0;
        FUN_00406de0(ii.slot5, mm, 0x14e, 0, 100);
    }
    LoadStringA(DAT_006f7348, 0x268a, &DAT_006dace0, 0xff);
    ii.slot6 = &DAT_006dace0;
    FUN_00406de0(ii.slot6, xx, 0x3c, 4, 0xb);
    LoadStringA(DAT_006f7348, 0x268b, &DAT_006dace0, 0xff);
    ii.slot7 = &DAT_006dace0;
    uu = FUN_00406de0(ii.slot7, xx, 0x68, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268c, &DAT_006dace0, 0xff);
    ii.slot8 = &DAT_006dace0;
    jj = FUN_00406de0(ii.slot8, xx, 0x75, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268d, &DAT_006dace0, 0xff);
    ii.slot9 = &DAT_006dace0;
    tt = FUN_00406de0(ii.slot9, xx, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x26ab, &DAT_006dace0, 0xff);
    ii.slot10 = &DAT_006dace0;
    hh = FUN_00406de0(ii.slot10, 0x182, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268e, &DAT_006dace0, 0xff);
    ii.slot11 = &DAT_006dace0;
    rr = FUN_00406de0(ii.slot11, 0x1f0, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268f, &DAT_006dace0, 0xff);
    ii.slot12 = &DAT_006dace0;
    dd = FUN_00406de0(ii.slot12, xx, 0x9c, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2690, &DAT_006dace0, 0xff);
    ii.slot13 = &DAT_006dace0;
    aa = FUN_00406de0(ii.slot13, 0x1c4, 0x9c, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
    ii.slot14 = &DAT_006dace0;
    kk = FUN_00406de0(ii.slot14, xx, 0xb5, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(DAT_006f7348, 0x2692, &DAT_006dace0, 0xff);
        ii.slot15 = &DAT_006dace0;
        FUN_00406de0(ii.slot15, kk + 5, 0xb5, 0, 100);
        LoadStringA(DAT_006f7348, 0x2693, &DAT_006dace0, 0xff);
        ii.slot16 = &DAT_006dace0;
        kk = FUN_00406de0(ii.slot16, kk + 5, 0xc9, 0, 100);
    }
    LoadStringA(DAT_006f7348, 0x268a, &DAT_006dace0, 0xff);
    ii.slot17 = &DAT_006dace0;
    FUN_00406de0(ii.slot17, nn, 0x3c, 4, 0xb);
    LoadStringA(DAT_006f7348, 0x268b, &DAT_006dace0, 0xff);
    ii.slot18 = &DAT_006dace0;
    uu = FUN_00406de0(ii.slot18, nn, 0x68, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268c, &DAT_006dace0, 0xff);
    ii.slot19 = &DAT_006dace0;
    jj = FUN_00406de0(ii.slot19, nn, 0x75, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268d, &DAT_006dace0, 0xff);
    ii.slot20 = &DAT_006dace0;
    tt = FUN_00406de0(ii.slot20, nn, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x26ab, &DAT_006dace0, 0xff);
    ii.slot21 = &DAT_006dace0;
    hh = FUN_00406de0(ii.slot21, 0x54, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268e, &DAT_006dace0, 0xff);
    ii.slot22 = &DAT_006dace0;
    rr = FUN_00406de0(ii.slot22, 0xc3, 0x83, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x268f, &DAT_006dace0, 0xff);
    ii.slot23 = &DAT_006dace0;
    dd = FUN_00406de0(ii.slot23, nn, 0x9c, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2690, &DAT_006dace0, 0xff);
    ii.slot24 = &DAT_006dace0;
    aa = FUN_00406de0(ii.slot24, 0x96, 0x9c, 0, 0xc1);
    LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
    ii.slot25 = &DAT_006dace0;
    kk = FUN_00406de0(ii.slot25, nn, 0xb5, 0, 0xc1);
    if (DAT_006e9328 != 7) {
        LoadStringA(DAT_006f7348, 0x2692, &DAT_006dace0, 0xff);
        ii.slot26 = &DAT_006dace0;
        FUN_00406de0(ii.slot26, kk + 5, 0xb5, 0, 100);
        LoadStringA(DAT_006f7348, 0x2693, &DAT_006dace0, 0xff);
        ii.slot27 = &DAT_006dace0;
        kk = FUN_00406de0(ii.slot27, kk + 5, 0xc9, 0, 100);
    }
    else {
        kk = kk + 0x7d;
    }
    hh = hh - 4;
    DAT_006dd4f8 = 0xb;
    switch(DAT_006e9328) {
    case 4:
        FUN_004037b0(*(unsigned int *)(&DAT_006b3d38 + DAT_006e8b04 * 0x4c), aa + 5, 0x9c, 0);
        FUN_004a61e0(&DAT_00715e64, *(unsigned int *)(&DAT_006b3d44 + DAT_006e8b04 * 0x4c), kk + 5,
            0xb5, 0);
        FUN_004a61e0(&DAT_00715e68, *(unsigned int *)(&DAT_006b3d48 + DAT_006e8b04 * 0x4c), kk + 5,
            0xc9, 0);
        FUN_004a61e0(&DAT_00715e6c, *(unsigned int *)(&DAT_006b3d34 + DAT_006e8b04 * 0x4c), dd + 5,
            0x9c, 0);
        FUN_004037b0((int)*(short *)(&DAT_006b3d3e + DAT_006e8b04 * 0x4c), tt + 5, 0x83, 0);
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006b3d40)[DAT_006e8b04 * 0x4c]], rr + 5, 0x83, 0
            );
        FUN_004039a0(&DAT_006b10e0 + (char)(&DAT_006b3d30)[DAT_006e8b04 * 0x4c] * 0x14, jj + 5, 0x75
            , 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006b3d42 + DAT_006e8b04 * 0x4c)],
            hh + 5, 0x83, 0);
        LoadStringA(DAT_006f7348, 0x1951, &DAT_006dace0, 0xff);
        ii.slot28 = &DAT_006dace0;
        FUN_004039a0(ii.slot28, uu + 5, 0x69, 0);
        FUN_004037b0((int)*(short *)(&DAT_006b3d3e + DAT_0069c994 * 0x4c), tt * 1 + gg + 5, 0x83, 0
            );
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006b3d40)[DAT_0069c994 * 0x4c]],
            rr + gg + 5, 0x83, 0);
        ll = &DAT_006b10e0 + (char)(&DAT_006b3d30)[DAT_0069c994 * 0x4c] * 0x14;
        FUN_004039a0(ll, jj + gg + 5, 0x75, 0);
        if (DAT_0069c994 == 0x20) {
            LoadStringA(DAT_006f7348, 0x1fef, &DAT_006dace0, 0xff);
            ii.slot29 = &DAT_006dace0;
            sprintf(qq, ii.slot29,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        else if ((&DAT_0069eb3b)[(char)(&DAT_006b3d31)[DAT_0069c994 * 0x4c] * 0xe78] == 2) {
            LoadStringA(DAT_006f7348, 0x1950, &DAT_006dace0, 0xff);
            ii.slot30 = &DAT_006dace0;
            sprintf(qq, ii.slot30, &DAT_0069e0f0 + 0x104);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1950, &DAT_006dace0, 0xff);
            ii.slot31 = &DAT_006dace0;
            sprintf(qq, ii.slot31,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        FUN_004039a0(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(DAT_006f7348, 0x1953, &DAT_006dace0, 0xff);
        ii.slot32 = &DAT_006dace0;
        sprintf(qq, ii.slot32, (int)DAT_00716120);
        FUN_004039a0(qq, nn, 0x51, 6);
        LoadStringA(DAT_006f7348, 0x1953, &DAT_006dace0, 0xff);
        ii.slot33 = &DAT_006dace0;
        sprintf(qq, ii.slot33, DAT_00716120 + 1);
        FUN_004039a0(qq, xx, 0x51, 6);
        FUN_004a61e0(&DAT_00715e70, *(unsigned int *)(&DAT_006b3d34 + DAT_0069c994 * 0x4c),
            dd + gg + 5, 0x9c, 0);
        FUN_004037b0(*(unsigned int *)(&DAT_006b3d38 + DAT_0069c994 * 0x4c), aa + gg + 5, 0x9c, 0
            );
        FUN_004a61e0(&DAT_00715e74, *(unsigned int *)(&DAT_006b3d44 + DAT_0069c994 * 0x4c),
            kk + gg + 6, 0xb5, 0);
        FUN_004a61e0(&DAT_00715e78, *(unsigned int *)(&DAT_006b3d48 + DAT_0069c994 * 0x4c),
            kk + gg + 6, 0xc9, 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006b3d42 + DAT_0069c994 * 0x4c)],
            hh + gg + 5, 0x83, 0);
        if ((&DAT_0069f2b5)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] == 3) {
            pp = 1;
        }
        break;
    case 5:
        FUN_004037b0(*(unsigned int *)(&DAT_006ac4e8 + DAT_006e8b04 * 0x4c), aa + 5, 0x9c, 0);
        FUN_004a61e0(&DAT_00715e7c, *(unsigned int *)(&DAT_006ac4f4 + DAT_006e8b04 * 0x4c), kk + 5,
            0xb5, 0);
        FUN_004a61e0(&DAT_00715e80, *(unsigned int *)(&DAT_006ac4f8 + DAT_006e8b04 * 0x4c), kk + 5,
            0xc9, 0);
        FUN_004a61e0(&DAT_00715e84, *(unsigned int *)(&DAT_006ac4e4 + DAT_006e8b04 * 0x4c), dd + 5,
            0x9c, 0);
        FUN_004037b0((int)*(short *)(&DAT_006ac4ee + DAT_006e8b04 * 0x4c), tt + 5, 0x83, 0);
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006ac4f0)[DAT_006e8b04 * 0x4c]], rr + 5, 0x83, 0
            );
        FUN_004039a0(&DAT_006aceb0 + (char)(&DAT_006ac4e0)[DAT_006e8b04 * 0x4c] * 0x14, jj + 5, 0x75
            , 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006ac4f2 + DAT_006e8b04 * 0x4c)],
            hh + 5, 0x83, 0);
        LoadStringA(DAT_006f7348, 0x1956, &DAT_006dace0, 0xff);
        ii.slot34 = &DAT_006dace0;
        FUN_004039a0(ii.slot34, uu + 5, 0x68, 0);
        FUN_004037b0((int)*(short *)(&DAT_006ac4ee + DAT_0069c994 * 0x4c), tt * 1 + gg + 5, 0x83, 0
            );
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006ac4f0)[DAT_0069c994 * 0x4c]],
            rr + gg + 5, 0x83, 0);
        ll = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[DAT_0069c994 * 0x4c] * 0x14;
        FUN_004039a0(ll, jj + gg + 5, 0x75, 0);
        if (DAT_0069c994 == 0x20) {
            LoadStringA(DAT_006f7348, 0x1ff0, &DAT_006dace0, 0xff);
            ii.slot35 = &DAT_006dace0;
            sprintf(qq, ii.slot35,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        else if ((&DAT_0069eb3b)[(char)(&DAT_006ac4e1)[DAT_0069c994 * 0x4c] * 0xe78] == 2) {
            LoadStringA(DAT_006f7348, 0x1955, &DAT_006dace0, 0xff);
            ii.slot36 = &DAT_006dace0;
            sprintf(qq, ii.slot36, &DAT_0069e0f0 + 0x104);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1955, &DAT_006dace0, 0xff);
            ii.slot37 = &DAT_006dace0;
            sprintf(qq, ii.slot37,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        FUN_004039a0(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(DAT_006f7348, 0x1958, &DAT_006dace0, 0xff);
        ii.slot38 = &DAT_006dace0;
        sprintf(qq, ii.slot38, (int)DAT_00716120);
        FUN_004039a0(qq, nn, 0x51, 6);
        LoadStringA(DAT_006f7348, 0x1958, &DAT_006dace0, 0xff);
        ii.slot39 = &DAT_006dace0;
        sprintf(qq, ii.slot39, DAT_00716120 + 1);
        FUN_004039a0(qq, xx, 0x51, 6);
        FUN_004a61e0(&DAT_00715e88, *(unsigned int *)(&DAT_006ac4e4 + DAT_0069c994 * 0x4c),
            dd + gg + 5, 0x9c, 0);
        FUN_004037b0(*(unsigned int *)(&DAT_006ac4e8 + DAT_0069c994 * 0x4c), aa + gg + 5, 0x9c, 0
            );
        FUN_004a61e0(&DAT_00715e8c, *(unsigned int *)(&DAT_006ac4f4 + DAT_0069c994 * 0x4c),
            kk + gg + 5, 0xb5, 0);
        FUN_004a61e0(&DAT_00715e90, *(unsigned int *)(&DAT_006ac4f8 + DAT_0069c994 * 0x4c),
            kk + gg + 5, 0xc9, 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006ac4f2 + DAT_0069c994 * 0x4c)],
            hh + gg + 5, 0x83, 0);
        if ((&DAT_0069f2f7)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] == 3) {
            pp = 1;
        }
        break;
    case 6:
        FUN_004037b0(*(unsigned int *)(&DAT_006ad158 + DAT_006e8b04 * 0x4c), aa + 5, 0x9c, 0);
        FUN_004a61e0(&DAT_00715e94, *(unsigned int *)(&DAT_006ad164 + DAT_006e8b04 * 0x4c), kk + 5,
            0xb5, 0);
        FUN_004a61e0(&DAT_00715e98, *(unsigned int *)(&DAT_006ad168 + DAT_006e8b04 * 0x4c), kk + 5,
            0xc9, 0);
        FUN_004a61e0(&DAT_00715e9c, *(unsigned int *)(&DAT_006ad154 + DAT_006e8b04 * 0x4c), dd + 5,
            0x9c, 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006ad162 + DAT_006e8b04 * 0x4c)],
            hh + 5, 0x83, 0);
        FUN_004037b0((int)*(short *)(&DAT_006ad15e + DAT_006e8b04 * 0x4c), tt + 5, 0x83, 0);
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006ad160)[DAT_006e8b04 * 0x4c]], rr + 5, 0x83, 0
            );
        FUN_004039a0(&DAT_0069dc50 + (char)(&DAT_006ad150)[DAT_006e8b04 * 0x4c] * 0x14, jj + 5, 0x75
            , 0);
        LoadStringA(DAT_006f7348, 0x195b, &DAT_006dace0, 0xff);
        ii.slot40 = &DAT_006dace0;
        FUN_004039a0(ii.slot40, uu + 5, 0x68, 0);
        FUN_004037b0((int)*(short *)(&DAT_006ad15e + DAT_0069c994 * 0x4c), tt * 1 + gg + 5, 0x83, 0
            );
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_006ad160)[DAT_0069c994 * 0x4c]],
            rr + gg + 5, 0x83, 0);
        ll = &DAT_0069dc50 + (char)(&DAT_006ad150)[DAT_0069c994 * 0x4c] * 0x14;
        FUN_004039a0(ll, jj + gg + 5, 0x75, 0);
        if (DAT_0069c994 == 0x20) {
            LoadStringA(DAT_006f7348, 0x1ff1, &DAT_006dace0, 0xff);
            ii.slot41 = &DAT_006dace0;
            sprintf(qq, ii.slot41,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ad151)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        else if ((&DAT_0069eb3b)[(char)(&DAT_006ad151)[DAT_0069c994 * 0x4c] * 0xe78] == 2) {
            LoadStringA(DAT_006f7348, 0x195a, &DAT_006dace0, 0xff);
            ii.slot42 = &DAT_006dace0;
            sprintf(qq, ii.slot42, &DAT_0069e0f0 + 0x104);
        }
        else {
            LoadStringA(DAT_006f7348, 0x195a, &DAT_006dace0, 0xff);
            ii.slot43 = &DAT_006dace0;
            sprintf(qq, ii.slot43,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_006ad151)[DAT_0069c994 * 0x4c] * 0xe78] * 0x14
                );
        }
        FUN_004039a0(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(DAT_006f7348, 0x195d, &DAT_006dace0, 0xff);
        ii.slot44 = &DAT_006dace0;
        sprintf(qq, ii.slot44, (int)DAT_00716120);
        FUN_004039a0(qq, nn, 0x51, 6);
        LoadStringA(DAT_006f7348, 0x195d, &DAT_006dace0, 0xff);
        ii.slot45 = &DAT_006dace0;
        sprintf(qq, ii.slot45, DAT_00716120 + 1);
        FUN_004039a0(qq, xx, 0x51, 6);
        FUN_004a61e0(&DAT_00715ea0, *(unsigned int *)(&DAT_006ad154 + DAT_0069c994 * 0x4c),
            dd + gg + 5, 0x9c, 0);
        FUN_004037b0(*(unsigned int *)(&DAT_006ad158 + DAT_0069c994 * 0x4c), aa + gg + 5, 0x9c, 0
            );
        FUN_004a61e0(&DAT_00715ea4, *(unsigned int *)(&DAT_006ad164 + DAT_0069c994 * 0x4c),
            kk + gg + 5, 0xb5, 0);
        FUN_004a61e0(&DAT_00715ea8, *(unsigned int *)(&DAT_006ad168 + DAT_0069c994 * 0x4c),
            kk + gg + 5, 0xc9, 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_006ad162 + DAT_0069c994 * 0x4c)],
            hh + gg + 6, 0x83, 0);
        if ((&DAT_0069f2d6)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] == 3) {
            pp = 1;
        }
        break;
    case 7:
        FUN_00422870();
        FUN_00422940();
        FUN_004037b0(*(unsigned int *)(&DAT_0069d248 + DAT_006e8b04 * 0x4e), aa + 5, 0x9c, 0);
        FUN_004039a0(&DAT_00715eac, FUN_004037b0((&DAT_0069d254)[DAT_006e8b04 * 0x4e], kk + 5, 0xb5, 0) + 2, 0xb5, 0);
        FUN_004a61e0(&DAT_00715eb0, *(unsigned int *)(&DAT_0069d244 + DAT_006e8b04 * 0x4e), dd + 5,
            0x9c, 0);
        FUN_004037b0((int)*(short *)(&DAT_0069d24e + DAT_006e8b04 * 0x4e), tt + 5, 0x83, 0);
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_0069d250)[DAT_006e8b04 * 0x4e]], rr + 5, 0x83, 0
            );
        FUN_004039a0(&DAT_006b30e0 + (char)(&DAT_0069d240)[DAT_006e8b04 * 0x4e] * 0x14, jj + 5, 0x75
            , 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_0069d252 + DAT_006e8b04 * 0x4e)],
            hh + 5, 0x83, 0);
        LoadStringA(DAT_006f7348, 0x1960, &DAT_006dace0, 0xff);
        ii.slot46 = &DAT_006dace0;
        FUN_004039a0(ii.slot46, uu + 5, 0x68, 0);
        FUN_004037b0((int)*(short *)(&DAT_0069d24e + DAT_0069c994 * 0x4e), tt * 1 + gg + 5, 0x83, 0
            );
        FUN_004039a0((&PTR_s_Fair_0071cd30)[(char)(&DAT_0069d250)[DAT_0069c994 * 0x4e]],
            rr + gg + 5, 0x83, 0);
        ll = &DAT_006b30e0 + (char)(&DAT_0069d240)[DAT_0069c994 * 0x4e] * 0x14;
        FUN_004039a0(ll, jj + gg + 5, 0x75, 0);
        if (DAT_0069c994 == 0x20) {
            LoadStringA(DAT_006f7348, 0x1ff2, &DAT_006dace0, 0xff);
            ii.slot47 = &DAT_006dace0;
            sprintf(qq, ii.slot47,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_0069d241)[DAT_0069c994 * 0x4e] * 0xe78] * 0x14
                );
        }
        else if ((&DAT_0069eb3b)[(char)(&DAT_0069d241)[DAT_0069c994 * 0x4e] * 0xe78] == 2) {
            LoadStringA(DAT_006f7348, 0x195f, &DAT_006dace0, 0xff);
            ii.slot48 = &DAT_006dace0;
            sprintf(qq, ii.slot48, &DAT_0069e0f0 + 0x104);
        }
        else {
            LoadStringA(DAT_006f7348, 0x195f, &DAT_006dace0, 0xff);
            ii.slot49 = &DAT_006dace0;
            sprintf(qq, ii.slot49,
                &DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[(char)(&DAT_0069d241)[DAT_0069c994 * 0x4e] * 0xe78] * 0x14
                );
        }
        FUN_004039a0(qq, uu + gg + 5, 0x68, 0);
        LoadStringA(DAT_006f7348, 0x1962, &DAT_006dace0, 0xff);
        ii.slot50 = &DAT_006dace0;
        sprintf(qq, ii.slot50, (int)DAT_00716120);
        FUN_004039a0(qq, nn, 0x51, 6);
        LoadStringA(DAT_006f7348, 0x1962, &DAT_006dace0, 0xff);
        ii.slot51 = &DAT_006dace0;
        sprintf(qq, ii.slot51, DAT_00716120 + 1);
        FUN_004039a0(qq, xx, 0x51, 6);
        FUN_004a61e0(&DAT_00715eb4, *(unsigned int *)(&DAT_0069d244 + DAT_0069c994 * 0x4e),
            dd + gg + 5, 0x9c, 0);
        FUN_004037b0(*(unsigned int *)(&DAT_0069d248 + DAT_0069c994 * 0x4e), aa + gg + 5, 0x9c, 0
            );
        FUN_004039a0(&DAT_00715eb8, FUN_004037b0((&DAT_0069d254)[DAT_0069c994 * 0x4e], kk + gg + 5, 0xb5, 0) + 2, 0xb5, 0);
        FUN_004039a0((&PTR_s_Very_Low_0071cd88)[*(short *)(&DAT_0069d252 + DAT_0069c994 * 0x4e)],
            hh + gg + 5, 0x83, 0);
        FUN_0049d850(0x1cc, 0x14a, 0x96, 0x16);
        FUN_0049d850(0x1f0, 0x137, 0x24, 0x16);
        DAT_006dd4f8 = 100;
        LoadStringA(DAT_006f7348, 0x1964, &DAT_006dace0, 0xff);
        ii.slot52 = &DAT_006dace0;
        FUN_004039a0(ii.slot52, 499, 0x138, 0);
        LoadStringA(DAT_006f7348, 0x1965, &DAT_006dace0, 0xff);
        ii.slot53 = &DAT_006dace0;
        FUN_004039a0(ii.slot53, 499, 0x149, 0);
        if ((&DAT_0069f318)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] == 3) {
            pp = 1;
        }
        break;
    }
    if (pp == 1) {
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x1966, &DAT_006dace0, 0xff);
        ii.slot54 = &DAT_006dace0;
        FUN_004039a0(ii.slot54, 0x41, 0xf4, 0);
        LoadStringA(DAT_006f7348, 0x1967, &DAT_006dace0, 0xff);
        ii.slot55 = &DAT_006dace0;
        FUN_004039a0(ii.slot55, 0x41, 0x103, 0);
        FUN_00450010(DAT_0071760c - 1);
        DAT_0071760c = DAT_006ba6e4 - 5;
    }
    else {
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x1969, &DAT_006dace0, 0xff);
        ii.slot56 = &DAT_006dace0;
        ww = FUN_004039a0(ii.slot56, 0x1e, 0xf4, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(ll, ww + 4, 0xf4, 0);
    }
}
