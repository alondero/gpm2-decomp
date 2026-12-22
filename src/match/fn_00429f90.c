// MATCH: exact
// Oracle function at virtual address 0x00429f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_mtcstrip_pcx_00715f44[];
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00411d80(char *param_1, unsigned int param_2);

void FUN_00429f90(void)
{
    int pp;
    int ff;

    pp = DAT_006dd4f8;
    if (DAT_00645d02 != 10) {
    }
    else {
        FUN_00411d80(s_mtcstrip_pcx_00715f44, 0x24);
        DAT_006dd4f8 = 10;
        LoadStringA(DAT_006f7348, 0x2210, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        FUN_00403d00(ff, 300, 4, 7);
    }
}
