// MATCH: exact
// Oracle function at virtual address 0x0047b670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0067dc10;
extern unsigned char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern unsigned char DAT_0067dc40;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
extern unsigned char DAT_00718680;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_0047b670(void)
{
    unsigned int local_34;
    int uVar1;
    int ff;
    int ss;
    char local_2c [40];

    local_34 = 0;
    FUN_0044ad40(2, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x18a7, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_00406de0(ff, 0x14, 0x1e, 0, 0xdc);
    for (; (int)local_34 < 10; local_34 = local_34 + 1) {
        if ((&DAT_0067dc30)[local_34] != 0xff) {
            if (DAT_0067dc25 == local_34) {
                uVar1 = 100;
            }
            else {
                uVar1 = 0xb;
            }
            FUN_00406de0((&PTR_s_Alonso_Oil_0071e380)[(unsigned char)(&DAT_0067dc30)[local_34]], 0x14,
                local_34 * 0x12 + 0x32, 0, uVar1);
            DAT_006dd4f8 = uVar1;
            FUN_004a61e0(&DAT_00718680, *(unsigned int *)(&DAT_0067dc40 + local_34 * 4), DAT_006e8eec + 0x82,
                local_34 * 0x12 + 0x33 - 1 + DAT_006be744, 0);
            LoadStringA(DAT_006f7348, 0x18a8, &DAT_006dace0, 0xff);
            ss = (int)&DAT_006dace0;
            sprintf(local_2c, ss, (unsigned int)(unsigned char)(&DAT_0067dc10)[local_34]);
            FUN_00406de0(local_2c, 0xdc, local_34 * 0x12 + 0x32, 0, uVar1);
        }
    }
}
