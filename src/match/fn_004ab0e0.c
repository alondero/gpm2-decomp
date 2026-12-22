// MATCH: exact
// Oracle function at virtual address 0x004ab0e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0057b2ee;
extern short DAT_0061b262;
extern int DAT_00638ba8;
extern char DAT_0067db2a;
extern unsigned char DAT_0069eb3b;
extern short DAT_006b1ca2;
extern short DAT_006b1cac;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short _DAT_0064604c;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
unsigned char * FUN_004087b0(int param_1);
int FUN_00450270(int param_1, int param_2);
int FUN_004ab2b0(void);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_00523150(void);
unsigned int FUN_0052fb30(int param_1, UINT param_2);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_004ab0e0(void)
{
    struct {
        char *caption;
        char *format;
        char text[200];
        int index;
    } local;

    FUN_00450270(1, 1);
    FUN_00509e50(0x7f00);
    DAT_0061b262 = 5;
    if (DAT_0057b2ee == 0) {
        FUN_00523150();
    }
    FUN_004ab2b0();
    if (_DAT_0064604c != 0) {
        LoadStringA(DAT_006f7348, 0x3b10, &DAT_006dace0, 0xff);
        local.format = (char *)&DAT_006dace0;
        sprintf(local.text, local.format, FUN_004087b0((int)DAT_006b1ca2),
            (int)_DAT_006b1ca8, (int)_DAT_006b1caa, (int)DAT_006b1cac);
        DAT_0067db2a = 0;
        if (!((DAT_0057b2ee == 0) || ((DAT_0057b2ee != 99) && (DAT_0057b2ee != 1)))) {
        }
        else {
            LoadStringA(DAT_006f7348, 0x2404, &DAT_006e8a00, 0xff);
            local.caption = (char *)&DAT_006e8a00;
            FUN_00531b00(DAT_006e932c, local.text, local.caption, 0);
        }
    }
    for (local.index = 0; local.index < 0x27; local.index = local.index + 1) {
        if ((*(unsigned char *)(local.index * 0x606 + 0x514 + DAT_00638ba8) < 8) &&
            ((&DAT_0069eb3b)[*(short *)(local.index * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
            FUN_0052fb30(local.index, 0x3b9a);
        }
    }
}
