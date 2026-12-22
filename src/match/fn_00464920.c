// MATCH: exact
// Oracle function at virtual address 0x00464920.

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
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464bd0(int param_1, int param_2, int param_3, unsigned char param_4);
int FUN_00477e50(void);
int FUN_004e5950(unsigned int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00464920(void)
{
    int ff;
    int ss;

    if (DAT_00715090 == 1) {
        FUN_00406e20(0);
        FUN_00464a80(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c);
        FUN_00464a80((int)DAT_006dc7e0, DAT_0069c994, DAT_006b7414);
        FUN_00464bd0(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c, 1);
        FUN_00464bd0((int)DAT_006dc7e0, DAT_0069c994, DAT_006b7414, 0);
        FUN_004e5950(0x25, DAT_0069c994, (int)DAT_006dc7e0);
        LoadStringA(DAT_006f7348, 0x1ef0, &DAT_006e8a00, 0xff);
        ff = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x960, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, ss, ff, 0);
        FUN_00406e20(4);
        FUN_004641b0((int)DAT_006dc7e0, DAT_0069c99c);
        FUN_00477e50();
    }
    else if (DAT_00715090 == 0) {
        FUN_00406e20(4);
        FUN_00462e80();
    }
}
