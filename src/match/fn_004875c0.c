// MATCH: exact
// Oracle function at virtual address 0x004875c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638cf4;
extern short DAT_0064745c;
extern unsigned int DAT_0065123c;
extern char DAT_0066d254;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern unsigned int _DAT_0066d3b8;
int FUN_00407790(unsigned int param_1, unsigned int param_2);
int FUN_004823f0(unsigned int param_1, int param_2);
int FUN_0048b2a0(void);
int FUN_0049de50(void);
int FUN_0050b040(int param_1);
int FUN_0051eff0(void);
int FUN_0051f690(void);

void FUN_004875c0(void)
{
    _DAT_0066d3b8 = 0;
    DAT_00638cf4 = 1;
    if (((&DAT_0057b2ee)[0] != 0) && (DAT_0057b2e6 != 0)) {
    }
    else {
        if (DAT_0066dc37 == 5) {
            FUN_0049de50();
            if (DAT_0067db2b == 0) {
                FUN_0051f690();
                FUN_0051eff0();
                DAT_0064745c = 0xffff;
                DAT_0065123c = 0;
            }
        }
        if ((DAT_0066dc37 == 4) && ((&DAT_0067db2b)[0] == 0)) {
            DAT_0065123c = 0;
            FUN_0051eff0();
        }
        if ((DAT_0066dc37 == 2) && (DAT_0067db2b == 0)) {
            DAT_0065123c = 0;
        }
        DAT_0066d254 = 0;
    }
    FUN_0050b040(1);
    DAT_0066e508 = DAT_0066e508 | 0x100;
    DAT_0066e508 = DAT_0066e508 | 0x200;
    if ((DAT_0057b2ee != 0) && ((DAT_0066e508 & 8) == 0)) {
        if (DAT_0057b2e6 == 0) {
            if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
                FUN_00407790((void *)FUN_0048b2a0, 4);
            }
            else {
                FUN_00407790((void *)FUN_0048b2a0, 5);
            }
        }
        else {
        }
    }
    else {
        FUN_00407790((void *)FUN_0048b2a0, 10);
    }
    FUN_004823f0(0, 1);
}
