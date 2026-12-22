// MATCH: exact
// Oracle function at virtual address 0x004eb3f0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned short DAT_0066dc40;
extern short DAT_0066dc42;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00412760(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
char * FUN_00520450(char *param_1);
int strcpy();

void FUN_004eb3f0(void)
{
    struct {
        int ff;
        int ss;
        int local_50;
        unsigned int name;
        int width;
        int iVar1;
        int local_40;
        char local_3c[52];
        int local_8;
    } s;

    s.local_40 = DAT_005b0b04;
    s.local_50 = (unsigned int)DAT_005b0ae0;
    FUN_00412760();
    strcpy(s.local_3c, &DAT_005b0af0);
    FUN_00411bf0(s.local_3c);
    for (; s.local_40 < 0x168 && s.local_50 < 0x1a;) {
        s.local_8 = (int)(short)(&DAT_0066dc40)[s.local_50 * 7];
        s.iVar1 = (int)(short)(&DAT_0066dc42)[s.local_50 * 7];
        if ((&DAT_0066dc42)[s.local_50 * 7] != -1) {
            s.name = FUN_00520450(FUN_004087b0(s.local_8));
            FUN_004091c0(s.local_50, 0x32, s.local_40 - 3, 0x21, 0x21, DAT_00713cf0);
            FUN_004091c0((&DAT_0069eb33)[s.iVar1 * 0xe78], 0x1c2 - s.local_40, s.local_40, 0x80, 0x1e, DAT_006f7344);
            if ((&DAT_0069eb3b)[s.iVar1 * 0xe78] == '') {
                FUN_0040d810(s.name, 0x82, s.local_40, 0xe0, 0, 0);
            }
            else {
                FUN_0040d810(s.name, 0x82, s.local_40, 0xdc, 0, 0);
            }
            FUN_0040d810(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[s.iVar1 * 0xe78] * 0x14, 0x186, s.local_40,
                0xe0, 0, 0);
        }
        s.local_40 = s.local_40 + 0x23;
        s.local_50 = s.local_50 + 1;
    }
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x28) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        DAT_005b0ae0++;

        if (DAT_005b0ae0 == 0x1a) {
            DAT_005b0b04 = 0x168;
            DAT_005b0ae0 = 0;
        }
    }
    FUN_0049d850(0x32, 0x1e, 0x244, 0x28);
    FUN_0049d850(0x32, 0x168, 0x244, 0x1a);
    if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
        FUN_0044eb90(1, 0x40);
    }
    else {
        FUN_0044eb90(1, 0);
    }
    LoadStringA(DAT_006f7348, 0x7d2, &DAT_006dace0, 0xff);
    s.ss = (int)&DAT_006dace0;
    s.width = FUN_0040d810(s.ss, 0x15, 0x1b, 10, 0, 0);
    FUN_0040d810(s.local_3c, s.width, 0x1b, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x7d2, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    s.width = FUN_0040d810(s.ff, 0x13, 0x19, 0xdc, 0, 0);
    FUN_0040d810(s.local_3c, s.width, 0x19, 0xe0, 0, 0);
    FUN_0044d6a0(0x13, 0x19, 0x24e, 0x1e);
    FUN_0044d6a0(0x32, 0x3c, 0x24e, 300);
}
