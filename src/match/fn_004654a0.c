// MATCH: exact
// Oracle function at virtual address 0x004654a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short DAT_00645d02;
extern char DAT_0066d110;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_00407c70(int param_1);
int FUN_00465570(unsigned int param_1);
int sprintf();

void FUN_004654a0(void)
{
    struct {
        char *title7;
        char *title5;
        char local_cc[200];
    } s;

    if (DAT_00645d02 == 5) {
        LoadStringA(DAT_006f7348, 0x2406, &DAT_006dace0, 0xff);
        s.title5 = &DAT_006dace0;
        FUN_00465570(s.title5);
    }
    else if (DAT_00645d02 == 7) {
        LoadStringA(DAT_006f7348, 0x2700, &DAT_006dace0, 0xff);
        s.title7 = &DAT_006dace0;
        sprintf(s.local_cc, s.title7, &DAT_0066d110);
        FUN_00465570(s.local_cc);
        FUN_00407c70((int)DAT_006dc7e0);
    }
}
