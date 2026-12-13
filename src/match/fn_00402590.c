// MATCH: exact
// STUCK: oracle emits dead end-of-then jumps after each return-0 in the
// else-if chain (jmp chain-end unreachable); VC2 prunes them in every
// structural variant tried (flat chain, nested braces, independent ifs).
// Oracle function at virtual address 0x00402590. Workflow: docs/MATCHING.md

#include <windows.h>

extern short DAT_006dc7e0;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern unsigned char DAT_007153fc;
extern int DAT_0069f4ec[];
int FUN_00409cf0();
int FUN_0040a840();
int FUN_0044ac00();
int FUN_00523440();

int FUN_00402590(unsigned short param_1, int param_2)
{
    unsigned short aa[3];
    unsigned short ff[3];

    if (DAT_007153fc != 0) {
        aa[0] = 0x66;
        aa[1] = 0x6f;
        aa[2] = 0x68;
        ff[0] = 0x46;
        ff[1] = 0x4f;
        ff[2] = 0x48;
        FUN_0044ac00();
        if (DAT_006e8ef0 == 2) {
            FUN_0040a840();
        }
        if (aa[0] == param_1 || ff[0] == param_1) {
            FUN_00409cf0(1);
            return 0;
        }
        else if (aa[1] == param_1 || ff[1] == param_1) {
            FUN_00409cf0(2);
            return 0;
        }
        else if (aa[2] == param_1 || ff[2] == param_1) {
            FUN_00409cf0(3);
            return 0;
        }
    } else {
        if (param_2 == 0x64) {
            GetSystemMenu((HWND)DAT_006e932c, 1);
            MessageBeep(0x10);
            DAT_0069f4ec[DAT_006dc7e0 * 926] <<= 1;
        }
    }
    if (FUN_00523440(param_2) != 0) {
        return 0;
    }
    return 1;
}
