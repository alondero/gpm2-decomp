// MATCH: exact
// Oracle function at virtual address 0x0047f9b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c998;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern char DAT_00718738;
extern char DAT_00718740;
extern char DAT_00718748;
extern char DAT_0071874c;
extern char DAT_00718750;
extern char DAT_00718754;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_0047f9b0(void)
{
    struct {
        int tail;
        int rowtext;
        int head5;
        int head4;
        int head3;
        int head2;
        int head1;
        int oils;
        int local_fc;
        unsigned int local_f8;
        int iVar1;
        char local_f0[232];
        unsigned int local_8;
    } s;

    s.local_fc = 0;
    s.local_f8 = DAT_0069c998;
    s.local_8 = 0;
    FUN_0040bd30(0x46);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x25e5, &DAT_006e8a00, 0xff);
    s.oils = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x3b3c, &DAT_006dace0, 0xff);
    s.head1 = (int)&DAT_006dace0;
    FUN_004e4810(s.head1, s.oils, 0x5f, 100);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1fab, &DAT_006dace0, 0xff);
    s.head2 = (int)&DAT_006dace0;
    FUN_004039a0(s.head2, 100, 0x86, 0);
    LoadStringA(DAT_006f7348, 0x1fac, &DAT_006dace0, 0xff);
    s.head3 = (int)&DAT_006dace0;
    FUN_004039a0(s.head3, 200, 0x86, 0);
    LoadStringA(DAT_006f7348, 0x1fad, &DAT_006dace0, 0xff);
    s.head4 = (int)&DAT_006dace0;
    FUN_004039a0(s.head4, 0x129, 0x86, 0);
    LoadStringA(DAT_006f7348, 0x1fae, &DAT_006dace0, 0xff);
    s.head5 = (int)&DAT_006dace0;
    FUN_004039a0(s.head5, 0x18d, 0x86, 0);
    for (; (s.local_fc < 10 && (s.local_f8 < 0x16)); s.local_fc = s.local_fc + 1, s.local_f8 = s.local_f8 + 1) {
        s.iVar1 = s.local_fc * 0x14 + 0x9b;
        if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8] == 0xff) {
            DAT_006dd4f8 = 0xb;
            LoadStringA(DAT_006f7348, 8000, &DAT_006dace0, 0xff);
            s.rowtext = (int)&DAT_006dace0;
            FUN_004039a0(s.rowtext, 100, s.iVar1, 0);
            FUN_004039a0(&DAT_00718738, 0x129, s.iVar1, 0);
            FUN_004039a0(&DAT_00718740, 0x18d, s.iVar1, 0);
        }
        else {
            DAT_006dd4f8 = 0xdc;
            FUN_004039a0((&PTR_s_Alonso_Oil_0071e380)
                [(unsigned char)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8]], 100, s.iVar1, 0);
            FUN_004a61e0(&DAT_00718748,
                ((unsigned int *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.local_f8] /
                (unsigned int)(unsigned char)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.local_f8], 0x129, s.iVar1, 0);
            sprintf(s.local_f0, &DAT_0071874c, (unsigned int)(unsigned char)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.local_f8]);
            FUN_004039a0(s.local_f0, 0x18d, s.iVar1, 0);
        }
        sprintf(s.local_f0, &DAT_00718750, (char)s.local_f8 + 0x41);
        FUN_004039a0(s.local_f0, 200, s.iVar1, 0);
    }
    DAT_006dd4f8 = 0xb;
    for (s.local_f8 = 0; s.local_f8 < 0x16; s.local_f8 = s.local_f8 + 1) {
        if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.local_f8] != 0xff) {
            s.local_8 = s.local_8 + (((int *)((int)&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.local_f8] *
                (unsigned int)(unsigned char)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.local_f8]) /
                (unsigned int)(unsigned char)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.local_f8];
        }
    }
    LoadStringA(DAT_006f7348, 0x1f4a, &DAT_006dace0, 0xff);
    s.tail = (int)&DAT_006dace0;
    sprintf(s.local_f0, s.tail, FUN_004a63f0(&DAT_00718754, s.local_8));
    FUN_004039a0(s.local_f0, 100, 0x176, 0);
}
