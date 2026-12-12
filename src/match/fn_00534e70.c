// MATCH: exact
// Oracle function at virtual address 0x00534e70. Workflow: docs/MATCHING.md

#include <windows.h>

extern int DAT_006f7348;
extern char DAT_006dace0[];
extern char DAT_0071c8f8[];
extern char DAT_0071c8fc[];
extern char DAT_0071c900[];
int FUN_00534f80();
int FUN_005351e0();

int FUN_00534e70(int param_1, char *param_2, int param_3, int param_4)
{
    struct {
        char *error1;
        char *error2;
        int zero;
        char buf[0x70];
    } f;

    f.zero = 0;
    lstrcpyA(f.buf, param_2);
    *(int *)(f.buf + 0x41) = param_3;
    *(int *)(f.buf + 0x45) = param_4;
    *(int *)(f.buf + 0x49) = (int)DAT_0071c8f8;
    *(int *)(f.buf + 0x4d) = 0;
    *(int *)(f.buf + 0x51) = 0x17;
    *(int *)(f.buf + 0x55) = (int)DAT_0071c8fc;
    *(int *)(f.buf + 0x59) = 0;
    *(int *)(f.buf + 0x5d) = 0x17;
    *(int *)(f.buf + 0x61) = (int)DAT_0071c900;
    *(int *)(f.buf + 0x65) = 0;
    *(int *)(f.buf + 0x69) = 0;
    if (f.zero != 0) {
        LoadStringA(DAT_006f7348, 0x3e8b, DAT_006dace0, 0xff);
        f.error2 = DAT_006dace0;
        FUN_00534f80(param_1, f.error2, f.zero);
        return 0;
    }
    if (FUN_005351e0() == 0) {
        LoadStringA(DAT_006f7348, 0x3e8c, DAT_006dace0, 0xff);
        f.error1 = DAT_006dace0;
        MessageBoxA(param_1, f.error1, "Grand Prix Manager 2", 0);
        return 0;
    }
    return 1;
}
