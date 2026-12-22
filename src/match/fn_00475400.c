// MATCH: exact
// Oracle function at virtual address 0x00475400.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strchr

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s___2d_00717dd8[];
extern char s__d__s_00717dd0[];
int sprintf();
int strchr();

char * FUN_00475400(char *param_1, unsigned int param_2, int param_3, int param_4)
{
    int text;

    LoadStringA(DAT_006f7348, param_3 + 0x834, &DAT_006dace0, 0xff);
    text = (int)&DAT_006dace0;
    sprintf(param_1, s__d__s_00717dd0, param_2, text);
    sprintf(strchr(param_1, 0), s___2d_00717dd8, param_4 % 100);
    return param_1;
}
