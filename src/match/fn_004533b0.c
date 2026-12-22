// MATCH: exact
// Oracle function at virtual address 0x004533b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c99c;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_006dace0;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Brazilian_0071e958;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int sprintf();

void FUN_004533b0(void)
{
    int cc;

    int local_d4;
    UINT local_d0;
    char local_cc [200];

    for (local_d4 = 0, local_d0 = DAT_0069c99c * 3 + 0x8c6; local_d4 < 3; local_d4 = local_d4 + 1) {
        LoadStringA(DAT_006f7348, local_d0, &DAT_006dace0, 0xff);
        cc = (int)&DAT_006dace0;
        sprintf(local_cc, cc,
            (&PTR_s_Brazilian_0071e958)[*(short *)(&DAT_0069defe + DAT_006e8b04 * 0x20)]);
        FUN_00406de0(local_cc, 0x12, local_d4 * 0x10 + 0x20, 0, 0xdc);
        local_d0 = local_d0 + 1;
    }
}
