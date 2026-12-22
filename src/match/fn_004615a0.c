// MATCH: exact
// Oracle function at virtual address 0x004615a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb5a;
extern char DAT_006b3d28;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_00717698;
int FUN_00406770(int param_1);
int FUN_00406e20(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_00450270(int param_1, int param_2);
int FUN_00461290(void);
int FUN_00473090(int param_1, int param_2, unsigned int param_3, int param_4);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
char *FUN_004a6370(int param_1);
int sprintf();

void FUN_004615a0(void)
{
#pragma pack(push, 1)
    struct {
        int vv;
        int ii;
        int ff;
        int local_d4;
        char local_cc [200];
    } _f;
#pragma pack(pop)

    _f.local_d4 = 0;
    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            DAT_0069c994 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            DAT_0069c994 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        FUN_00406770(0);
        break;
    case 1:
        LoadStringA(DAT_006f7348, DAT_0069c994 + 0x1cca, &DAT_006e8a00, 0xff);
        _f.ff = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1cdb, &DAT_006dace0, 0xff);
        _f.ii = (int)&DAT_006dace0;
        sprintf(_f.local_cc, _f.ii, _f.ff, FUN_004a6370(*(unsigned int *)(&DAT_00717698 + DAT_0069c994 * 4)));
        LoadStringA(DAT_006f7348, 0x1cd4, &DAT_006dace0, 0xff);
        _f.vv = (int)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, _f.local_cc, _f.vv, 4) == 6) {
            DAT_006b3d28 = 1;
            FUN_00475390((int)DAT_006dc7e0, 0x1c, *(unsigned int *)(&DAT_00717698 + DAT_0069c994 * 4));
            (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] = 0;
            FUN_00406e20(4);
            FUN_00473090(DAT_0069c994 + 4, DAT_0069c994 + 4, 0, 0);
            FUN_00450270(DAT_0069c994 + 4, 0);
            FUN_0044ead0(4);
            FUN_00461290();
        }
        break;
    }
}
