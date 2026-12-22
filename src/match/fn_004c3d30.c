// MATCH: exact
// Oracle function at virtual address 0x004c3d30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char DAT_005ca180;
extern unsigned int _DAT_005ca098;
int FUN_004c3dc0(void);
int FUN_00509d50(unsigned int param_1, unsigned int param_2, unsigned int param_3, LPCCH param_4, UINT param_5);

void FUN_004c3d30(void)
{
    if ((network_mode != 0) && (network_player == 0)) {
        if (network_mode == 2) {
            FUN_00509d50(0xfe, 0x40, _DAT_005ca098, &DAT_005ca180, 0xdc0);
            FUN_004c3dc0();
        }
        else {
            FUN_00509d50(0xfb, 0x40, _DAT_005ca098, &DAT_005ca180, 0xdc0);
        }
    }
    else {
        FUN_004c3dc0();
    }
}
