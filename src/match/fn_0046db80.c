// MATCH: exact
// Oracle function at virtual address 0x0046db80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
unsigned char * FUN_004a63b0(unsigned int param_1);
int sprintf();

unsigned int FUN_0046db80(int param_1, int param_2, unsigned int param_3)
{
    struct {
        char *body3;
        char *title3;
        char *title2;
        char *format;
        char *second;
        char *first;
        char local_cc[200];
    } s;

    if (*(int *)(&DAT_0069f136 + param_1 * 0xe78) < param_2) {
        LoadStringA(DAT_006f7348, 0x26fa, &DAT_006e8a00, 0xff);
        s.first = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x26f9, &DAT_006dace0, 0xff);
        s.second = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, s.second, s.first, 0);
    }
    else if (*(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) < param_3) {
        LoadStringA(DAT_006f7348, 0x26fb, &DAT_006dace0, 0xff);
        s.format = &DAT_006dace0;
        sprintf(s.local_cc, s.format, FUN_004a6370(param_3), FUN_004a63b0(*(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78)));
        LoadStringA(DAT_006f7348, 0x26fa, &DAT_006e8a00, 0xff);
        s.title2 = &DAT_006e8a00;
        FUN_0044d760(DAT_006e932c, s.local_cc, s.title2, 0);
    }
    else {
        if ((param_3 == 0) || (param_2 == 0)) {
            LoadStringA(DAT_006f7348, 0x26fa, &DAT_006e8a00, 0xff);
            s.title3 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x26fd, &DAT_006dace0, 0xff);
            s.body3 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, s.body3, s.title3, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
