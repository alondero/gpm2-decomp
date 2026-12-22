// MATCH: exact
// Oracle function at virtual address 0x004e85a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_0069eb24;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004e8650(void);

void FUN_004e85a0(void)
{
    struct {
        char *message;
        char *title;
    } local;

    if ((DAT_0069eb24 == 0) && (DAT_006adb1e == 0)) {
        LoadStringA(DAT_006f7348, 0x1b96, &DAT_006e8a00, 0xff);
        local.title = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b95, &DAT_006dace0, 0xff);
        local.message = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, local.message, local.title, 0x30);
        return;
    }
    else {
        FUN_00406e20(4);
    }
    FUN_004e8650();
}
