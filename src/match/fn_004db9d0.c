// MATCH: exact
// Oracle function at virtual address 0x004db9d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071a894;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427c40(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * FUN_00477ad0(char *param_1, char *param_2);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_004db9d0(int param_1)
{
    struct {
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        unsigned char local_104[52];
        int local_d0;
        char local_cc[200];
    } f;

    f.local_d0 = 0x7c;
    LoadStringA(DAT_006f7348, 0xfe8, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    sprintf(f.local_cc, f.cache1,
        FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[param_1 * 0xe78]],
        f.local_104));
    FUN_004039a0(f.local_cc, 0x78, f.local_d0, 0);
    f.local_d0 = f.local_d0 + 0x10;
    LoadStringA(DAT_006f7348, 0xfe6, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache2, 0x78, 100, 0);
    LoadStringA(DAT_006f7348, 0xfe7, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache3, 0x78, 0x57, 0);
    LoadStringA(DAT_006f7348, 0xfe9, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    sprintf(f.local_cc, f.cache4,
        FUN_004a63f0(&DAT_0071a894,
        *(unsigned int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
    f.local_d0 = f.local_d0 + 0x10;
    FUN_004039a0(f.local_cc, 0x78, f.local_d0, 0);
    LoadStringA(DAT_006f7348, 0xfea, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    sprintf(f.local_cc, f.cache5,
        &DAT_006b65f0 + *(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) * 0x94);
    f.local_d0 = f.local_d0 + 0x10;
    FUN_004039a0(f.local_cc, 0x78, f.local_d0, 0);
    LoadStringA(DAT_006f7348, 0xfec, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_00427c40(f.cache6, 0x122, f.local_d0 + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0xfec, &DAT_006dace0, 0xff);
    f.cache7 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache7, 0x122, f.local_d0 + 0x32, 0);
    f.local_d0 = f.local_d0 + 0x40;
    LoadStringA(DAT_006f7348, 0xfed, &DAT_006dace0, 0xff);
    f.cache8 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache8, 0x78, f.local_d0, 0);
}
