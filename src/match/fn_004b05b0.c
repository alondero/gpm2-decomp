// MATCH: exact
// Oracle function at virtual address 0x004b05b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_0066d26a;
extern char DAT_006adb22;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004b05b0(HFILE param_1)
{
    int local_10;
    unsigned int local_c;
    int local_8;
    int ii;
    int vv;

    _lread(param_1, &local_8, 4);
    _lread(param_1, &local_c, 4);
    if ((*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8) != local_8) ||
        ((unsigned char)(&DAT_006adb22)[*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] !=
        local_c)) {
        LoadStringA(DAT_006f7348, 0x17b6, &DAT_006dace0, 0xff);
        vv = (int)&DAT_006dace0;
        LoadStringA(DAT_006f7348, 0x17b5, &DAT_006dace0, 0xff);
        local_10 = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, local_10, vv, 0x30);
        return 1;
    }
    for (ii = 0; ii < DAT_0066d26a; ii = ii + 1) {
        if ((*(short *)(ii * 0x606 + 0x24 + DAT_00638ba8) == local_8) &&
            ((unsigned char)(&DAT_006adb22)[*(short *)(ii * 0x606 + 0x22 + DAT_00638ba8) * 0xae] ==
            local_c)) {
            _lread(param_1, (LPVOID)(ii * 0x606 + DAT_00638ba8 + 0x19a), 0x118);
            _lread(param_1, (LPVOID)(ii * 0x606 + DAT_00638ba8 + 0x3ca), 0x118);
            return 1;
        }
    }
    return 1;
}
