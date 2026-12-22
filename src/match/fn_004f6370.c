// MATCH: exact
// Oracle function at virtual address 0x004f6370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char s__s____s_0071b350[];
unsigned char * FUN_004087b0(int param_1);
unsigned int FUN_0051ef20(int param_1);
int sprintf();
int strcpy();

void FUN_004f6370(char *param_1)
{
    int local_8;
    int mm;
    int jj;

    local_8 = (int)DAT_00645d00;
    if (local_8 == -1) {
        LoadStringA(DAT_006f7348, 0x2521, &DAT_006dace0, 0xff);
        mm = (int)&DAT_006dace0;
        strcpy(param_1, mm);
    }
    else {
        if (DAT_00645fe0 == 0) {
            if (FUN_0051ef20((int)DAT_00645fe2) == 1) {
                local_8 = (int)DAT_00645fe2;
            }
        }
        LoadStringA(DAT_006f7348, 0x2521, &DAT_006dace0, 0xff);
        jj = (int)&DAT_006dace0;
        sprintf(param_1, s__s____s_0071b350, jj, FUN_004087b0((int)*(short *)(local_8 * 0x606 + 0x22 + DAT_00638ba8)));
    }
}
