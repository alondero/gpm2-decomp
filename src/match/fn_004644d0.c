// MATCH: exact
// Oracle function at virtual address 0x004644d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006b2250;
extern int DAT_006b7414;
extern int DAT_006be6f4;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006dd500;
extern int DAT_006f7348;
extern char DAT_00715f80;
extern char DAT_00717ae0;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern int _DAT_006e5738;
extern int _DAT_006e5750;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00404210(unsigned char param_1);
int FUN_00407470(void);
int FUN_00450270(int param_1, int param_2);
int FUN_00459110(void);
int FUN_00464030(void);
int FUN_00464750(void);
int FUN_00464920(void);
int FUN_00464cd0(int param_1, int param_2, int param_3);
int FUN_00476d50(int param_1, int param_2);
unsigned char * FUN_004a63f0(unsigned int param_1, unsigned int param_2);
int sprintf();
int strcpy();

void FUN_004644d0(void)
{
    struct {
        int ss;
        int ff;
        int vv;
        int local_d4;
        char local_d0[200];
        int local_8;
    } s;

    LoadStringA(DAT_006f7348, 0x12f5, &DAT_006dace0, 0xff);
    s.vv = (int)&DAT_006dace0;
    strcpy(&DAT_006dd500, s.vv);
    _DAT_006e5738 = 0x6e;
    _DAT_006e5750 = FUN_00404210(DAT_006dd500);
    FUN_00450270(0, 0);
    FUN_00450270(1, 0);
    DAT_006be6f4 = FUN_00464030;
    s.local_8 = FUN_00464cd0(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c);
    if (s.local_8 == -1) {
        if (DAT_00695f00 == FUN_00459110) {
            s.local_d4 = FUN_00476d50(DAT_0069c994, DAT_0069c99c - 0x13);
        }
        else {
            s.local_d4 = *(int *)(&DAT_006b2250 +
                (((unsigned int)(unsigned char)(&DAT_00715f80)[DAT_0069c99c] + DAT_0069c99c * 0x10) - 1) * 6);
        }
        LoadStringA(DAT_006f7348, 0x1f3b, &DAT_006dace0, 0xff);
        s.ff = (int)&DAT_006dace0;
        sprintf(s.local_d0, s.ff,
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
            FUN_004a63f0(&DAT_00717ae0, s.local_d4));
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(s.local_d0, 0xaf, 0x140, 0);
        DAT_006be6f4 = FUN_00464750;
        DAT_006b7414 = s.local_d4;
    }
    else {
        LoadStringA(DAT_006f7348, 0x1f3d, &DAT_006dace0, 0xff);
        s.ss = (int)&DAT_006dace0;
        sprintf(s.local_d0, s.ss,
            &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
            (&PTR_s_Electrical_System_0071d330)[s.local_8]);
        DAT_006dd4f8 = 0xb;
        FUN_004039a0(s.local_d0, 0xaf, 0x140, 0);
        DAT_006be6f4 = FUN_00464920;
        DAT_006b7414 = s.local_8;
    }
    FUN_00407470();
}
