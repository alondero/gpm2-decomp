// MATCH: exact
// Oracle function at virtual address 0x004f07e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004f09e0(unsigned int param_1, unsigned int param_2, int param_3)
{
    struct {
        char *high_message;
        char *high_title;
        char *low_message;
        char *low_title;
    } local;

    if (param_3 < 0x10) {
        LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
        local.low_title = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3aab, &DAT_006dace0, 0xff);
        local.low_message = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, local.low_message, local.low_title, 0);
    }
    else {
        if (0x30 < param_3) {
            LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
            local.high_title = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x270c, &DAT_006dace0, 0xff);
            local.high_message = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, local.high_message, local.high_title, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
