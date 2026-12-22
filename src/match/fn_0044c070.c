// MATCH: exact
// Oracle function at virtual address 0x0044c070.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf
#include "team.h"

extern int network_players;
extern unsigned char DAT_00589f1c;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern int app_instance;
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

    LoadStringA(app_instance, 0x3b93, &text_buffer, 0xff);
    gg = (int)&text_buffer;
    FUN_00509ad0(gg);
    for (jj = 0; jj < (&network_players)[0]; jj = jj + 1) {
        mm = 200;
        (*(int (__stdcall **)(int, int, unsigned int *, int *))(*(int *)DAT_0071eaa4 + 0x54))
            (DAT_0071eaa4, *(unsigned int *)((int)&DAT_00589f1c + jj * 0x22), ww,
            &mm);
        sprintf(pp, s__s____s_00717488, ww[2],
            &team_names + (unsigned int)teams[jj].name * 0x14);
        FUN_00509ad0(pp);
    }
    memset(pp, 0x2d, 199);
    FUN_00509ad0(pp);
}
