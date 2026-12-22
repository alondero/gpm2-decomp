// MATCH: exact
// Oracle function at virtual address 0x0044c070.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf

extern int DAT_0057b2ea;
extern unsigned char DAT_00589f1c;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
extern int DAT_0071eaa4;
extern char s__s____s_00717488[];
int FUN_00509ad0(LPARAM param_1);
int memset();
int sprintf();

void FUN_0044c070(void)
{
    int gg;

    unsigned int ww [50];
    int jj;
    int mm;
    char pp [200];

    LoadStringA(DAT_006f7348, 0x3b93, &DAT_006dace0, 0xff);
    gg = (int)&DAT_006dace0;
    FUN_00509ad0(gg);
    for (jj = 0; jj < (&DAT_0057b2ea)[0]; jj = jj + 1) {
        mm = 200;
        (*(int (__stdcall **)(int, int, unsigned int *, int *))(*(int *)DAT_0071eaa4 + 0x54))
            (DAT_0071eaa4, *(unsigned int *)((int)&DAT_00589f1c + jj * 0x22), ww,
            &mm);
        sprintf(pp, s__s____s_00717488, ww[2],
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[jj * 0xe78] * 0x14);
        FUN_00509ad0(pp);
    }
    memset(pp, 0x2d, 199);
    FUN_00509ad0(pp);
}
