// MATCH: exact
// Oracle function at virtual address 0x0044c1a0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memset
#undef strchr
#undef strcpy
#undef strlen

extern int DAT_0057b2ea;
extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00509ad0(LPARAM param_1);
int memset();
int strchr();
int strcpy();
int strlen();

void FUN_0044c1a0(void)
{
    int jj;
    int mm;

    struct frame {
        char local_2c4 [500];
        int local_d0;
        char local_cc [200];
    } pp;

    pp.local_2c4[0] = 0;
    pp.local_d0 = 0;
    LoadStringA(DAT_006f7348, 0x3b93, &DAT_006dace0, 0xff);
    jj = (int)&DAT_006dace0;
    FUN_00509ad0(jj);
    for (mm = 0; (&DAT_0057b2ea)[0] > mm; mm = mm + 1) {
        FUN_00509ad0(pp.local_cc);
        strcpy(strchr(pp.local_2c4, 0) + 1, pp.local_cc);
        pp.local_d0 = strlen(pp.local_cc) + 1;
    }
    memset(pp.local_cc, 0x2d, 0xc6);
    FUN_00509ad0(pp.local_cc);
    FUN_00506c40(0x67, 0, 0xfe, 0, pp.local_2c4, pp.local_d0);
}
