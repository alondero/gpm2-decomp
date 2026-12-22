// MATCH: exact
// Oracle function at virtual address 0x0047e770.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern char s_sponbutt_edy_007186c0[];
extern char s_sponpics_edy_007186d0[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0047e7f0(void);

void FUN_0047e770(void)
{
    FUN_0047e7f0();
    DAT_0069c994 = 0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_sponbutt_edy_007186c0, DAT_006dc704, 0xa500);
    FUN_00403340(s_sponpics_edy_007186d0, DAT_006dc704 + 0xa500, 0x300);
}
