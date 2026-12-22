// MATCH: exact
// Oracle function at virtual address 0x00417370.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_006adb21;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00417370(int param_1)
{
    struct {
        unsigned char *text_else;
        unsigned char *text_second;
        unsigned char *text_first;
        int top[1];
        int left;
    } local;

    local.top[0] = 0x2b;
    local.left = 0x153;
    if ((unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] == DAT_006dc7e0) {
        local.left = 0x24;
    }
    DAT_006dd4f8 = 0xb;
    if (DAT_0069c99c == 0) {
        LoadStringA(DAT_006f7348, 0x13e, &DAT_006dace0, 0xff);
        local.text_first = &DAT_006dace0;
        FUN_004039a0(local.text_first, local.top[0] + local.left, 100, 0);
    }
    else if (DAT_0069c99c == 1) {
        LoadStringA(DAT_006f7348, 0x13f, &DAT_006dace0, 0xff);
        local.text_second = &DAT_006dace0;
        FUN_004039a0(local.text_second, local.top[0] + local.left, 100, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
        local.text_else = &DAT_006dace0;
        FUN_004039a0(local.text_else, local.top[0] + local.left, 100, 0);
    }
    if ((param_1 & 4) == 0) {
        FUN_0044d670(local.left + 0x2b, 100, 10, 0x75);
    }
}
