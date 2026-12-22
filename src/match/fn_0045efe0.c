// MATCH: exact
// Oracle function at virtual address 0x0045efe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0068040c;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ea90(unsigned int param_1);
int FUN_00450160(int param_1, int param_2);
int FUN_00450270(int param_1, int param_2);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_004544d0(void);
int FUN_00457870(void);
int FUN_0045ee00(int param_1, int param_2);

void FUN_0045efe0(void)
{
    struct {
        int ss;
        int ff;
        int previous;
    } frame;

    switch (DAT_00715090) {
    case 1:
        DAT_0069c994 = DAT_0068040c;
        FUN_00406e20(0);
        break;
    case 0:
        if ((&DAT_0069eb3b)[*(int *)(&DAT_006e574c + (DAT_0069c994 + 2) * 0x40) * 0xe78] == 2) {
            LoadStringA(DAT_006f7348, 0x1ac5, &DAT_006e8a00, 0xff);
            frame.ff = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x8ac, &DAT_006dace0, 0xff);
            frame.ss = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, frame.ss, frame.ff, 0);
        }
        else {
            DAT_0069c994 = *(int *)(&DAT_006e574c + (DAT_0069c994 + 2) * 0x40);
            FUN_00406e20(0);
            if ((&DAT_0068040c)[0] != DAT_0069c994) {
                if (DAT_00695f00 == FUN_004544d0) {
                    FUN_00453b20();
                    if (DAT_006dc7e0 == DAT_0069c994) {
                        FUN_00450270(0x15, 0);
                        FUN_00450270(0x14, 0);
                    }
                    else {
                        FUN_00450160(0x14, 0);
                        FUN_00450160(0x15, 0);
                    }
                }
                else if (DAT_00695f00 == FUN_00457870) {
                    FUN_00453a20();
                    if (DAT_006dc7e0 == DAT_0069c994) {
                        FUN_00450270(0x13, 0);
                        FUN_00450270(0x18, 0);
                    }
                    else {
                        FUN_00450160(0x13, 0);
                        FUN_00450160(0x18, 0);
                    }
                }
                FUN_0044ea90(0);
            }
        }
        break;
    default:
        if (DAT_00715090 - 2 != DAT_0069c994) {
            frame.previous = DAT_0069c994;
            DAT_0069c994 = 0xffffffff;
            FUN_0045ee00(frame.previous, 1);
            DAT_0069c994 = DAT_00715090 - 2;
            FUN_0045ee00(DAT_0069c994, 1);
        }
        break;
    }
}
