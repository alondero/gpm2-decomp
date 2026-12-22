// MATCH: exact
// Oracle function at virtual address 0x00464030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern int DAT_006b7414;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
int FUN_00407470(void);
int FUN_0040d630(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464bd0(int param_1, int param_2, int param_3, unsigned char param_4);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_00477e50(void);
int FUN_004c9950(int param_1, int param_2);
int FUN_004e5950(unsigned int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00464030(void)
{
    int pp;
    int mm;

    if (DAT_00715090 == 1) {
        FUN_00406e20(0);
        LoadStringA(DAT_006f7348, 0x1ede, &DAT_006e8a00, 0xff);
        pp = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x960, &DAT_006dace0, 0xff);
        mm = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, mm, pp, 0);
        if (FUN_00475390((int)DAT_006dc7e0, 0x16, DAT_006b7414) != 3) {
            FUN_00464a80(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c);
            FUN_00464bd0(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c, 1);
            FUN_0040d630(1);
            FUN_004e5950(0x26, DAT_0069c994, 0);
            if (FUN_004c9950(DAT_0069c994, DAT_0069c99c) >= FUN_004c9950((int)DAT_006dc7e0, DAT_0069c99c)) {
                FUN_004641b0((int)DAT_006dc7e0, DAT_0069c99c);
            }
            FUN_00477e50();
        }
        else {
            FUN_00407470();
        }
    }
    else if (DAT_00715090 == 0) {
        FUN_00406e20(4);
        FUN_00462e80();
    }
}
