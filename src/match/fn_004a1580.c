// MATCH: exact
// Oracle function at virtual address 0x004a1580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_0066d26a;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int sprintf();
int strcpy();

void FUN_004a1580(void)
{
    struct {
        int ss;
        int cc;
        int vv;
        int ii;
        int ff;
        char local_48[68];
    } s;

    FUN_00427b70(0x1c, 0xb8, 0x82, 0xc, 0x28);
    FUN_00427b70(0xa8, 0xb8, 0x78, 0xc, 0x28);
    DAT_006dd4f8 = 10;
    if (!(((DAT_00645d00 + 0) < DAT_0066d26a) &&
        (*(short *)(DAT_00645d00 * 0x606 + 0x4e4 + DAT_00638ba8) != 9999))) {
        LoadStringA(DAT_006f7348, 0x1c05, &DAT_006dace0, 0xff);
        s.ff = (int)&DAT_006dace0;
        sprintf(s.local_48, s.ff);
    }
    else {
        if (*(short *)(DAT_00645d00 * 0x606 + 0x1a + DAT_00638ba8) < 1) {
            LoadStringA(DAT_006f7348, 0x2671, &DAT_006dace0, 0xff);
            s.ii = (int)&DAT_006dace0;
            sprintf(s.local_48, s.ii);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1c06, &DAT_006dace0, 0xff);
            s.vv = (int)&DAT_006dace0;
            sprintf(s.local_48, s.vv, (int)*(short *)(&DAT_00638818 + DAT_00645d00 * 0xe),
                (int)*(short *)(&DAT_0063881a + DAT_00645d00 * 0xe),
                (int)*(short *)(&DAT_0063881c + DAT_00645d00 * 0xe));
        }
    }
    FUN_004039a0(s.local_48, 0xab, 0xb7, 0);
    if (*(short *)(DAT_00645d00 * 0x606 + 0x4f4 + DAT_00638ba8) != 9999) {
        LoadStringA(DAT_006f7348, 0x1c07, &DAT_006dace0, 0xff);
        s.cc = (int)&DAT_006dace0;
        sprintf(s.local_48, s.cc, (int)*(short *)(DAT_00645d00 * 0x606 + 0x4f4 + DAT_00638ba8),
            (int)*(short *)(DAT_00645d00 * 0x606 + 0x4f6 + DAT_00638ba8),
            (int)*(short *)(DAT_00645d00 * 0x606 + 0x4f8 + DAT_00638ba8));
    }
    else {
        LoadStringA(DAT_006f7348, 0x1c08, &DAT_006dace0, 0xff);
        s.ss = (int)&DAT_006dace0;
        strcpy(s.local_48, s.ss);
    }
    FUN_004039a0(s.local_48, 0x1f, 0xb7, 0);
}
