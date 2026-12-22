// MATCH: exact
// Oracle function at virtual address 0x00477ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715080;
extern unsigned char DAT_007153fc;
extern char s_td_rad_pcx_00717e70[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
int sprintf();

void FUN_00477ce0(void)
{
    int iVar1;
    int iVar2;

    char local_68 [100];

    FUN_00411d80(s_td_rad_pcx_00717e70, 0x14);
    FUN_004126e0();
    DAT_00715080 = 0xff;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b38, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, 0x1e, 0x23, 4);
    LoadStringA(DAT_006f7348, 0x1edc, &DAT_006dace0, 0xff);
    iVar2 = (int)&DAT_006dace0;
    sprintf(local_68, iVar2,
        &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14);
    FUN_004039a0(local_68, 0x1e, 0x118, 0);
    (*(unsigned char *)((char *)&DAT_007153fc + 0)) = 0;
}
