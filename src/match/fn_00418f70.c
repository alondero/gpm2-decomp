// MATCH: exact
// Oracle function at virtual address 0x00418f70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c920;
extern unsigned int DAT_006b7414;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715d64;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_00418f70(void)
{
    char *pcVar1;
    char local_cc [200];

    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1feb, &DAT_006dace0, 0xff);
    pcVar1 = &DAT_006dace0;
    sprintf(local_cc, pcVar1, FUN_004a63f0(&DAT_00715d64, DAT_006b7414), DAT_0069c920);
    FUN_004039a0(local_cc, DAT_006e8eec + 0x19, 100, 0);
}
