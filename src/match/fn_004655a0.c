// MATCH: exact
// Oracle function at virtual address 0x004655a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069def6;
extern char DAT_0069eb35;
extern char DAT_0069eb66;
extern char DAT_006b47fa;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0046ec20(void);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
unsigned char * FUN_004a6370(unsigned int param_1);
int FUN_004cff40(int param_1, int param_2);
int FUN_004d0030(unsigned int param_1, int param_2);
int FUN_004d0200(int param_1, int param_2, unsigned short param_3);
int sprintf();

int FUN_004655a0(int param_1, int param_2)
{
    struct {
        char *title2;
        char *title1;
        unsigned int value;
        int result;
        char text[200];
    } s;

    s.value = FUN_004cff40(param_1, param_2);
    s.result = 0;
    if ((*(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) == -1) ||
        (0xfe <= *(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0))) {
        LoadStringA(DAT_006f7348, 0x242b, &DAT_006dace0, 0xff);
        s.title1 = &DAT_006dace0;
        sprintf(s.text, s.title1, FUN_004a6370(s.value));
        LoadStringA(DAT_006f7348, 0x67, &DAT_006dace0, 0xff);
        s.title2 = &DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, s.text, s.title2, 4) == 6) {
            FUN_004d0200(param_1, param_2, *(unsigned short *)(&DAT_0069eb66 + DAT_006dc7e0 * 0xe78) - 0x7cc);
            FUN_00475390((int)DAT_006dc7e0, 0xf, FUN_004d0030(param_1, 1));
            FUN_00475390((int)DAT_006dc7e0, 0x10,
                *(unsigned int *)
                (&DAT_0069def6 + (unsigned int)(unsigned char)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20));
            FUN_0046ec20();
            s.result = 1;
        }
    }
    else {
        s.result = 1;
    }
    return s.result;
}
