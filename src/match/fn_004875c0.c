// MATCH: exact
// Oracle function at virtual address 0x004875c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_00638cf4;
extern short DAT_0064745c;
extern unsigned int DAT_0065123c;
extern char DAT_0066d254;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char DAT_0067db2b;
extern unsigned int _DAT_0066d3b8;
int start_page_timer(unsigned int param_1, unsigned int param_2);
int FUN_004823f0(unsigned int param_1, int param_2);
int FUN_0048b2a0(void);
int FUN_0049de50(void);
int FUN_0050b040(int param_1);
int FUN_0051eff0(void);
int FUN_0051f690(void);

void FUN_004875c0(void)
{
    _DAT_0066d3b8 = 0;
    DAT_00638cf4 = 1;
    if (((&network_mode)[0] != 0) && (network_player != 0)) {
    }
    else {
        if (session_type == 5) {
            FUN_0049de50();
            if (DAT_0067db2b == 0) {
                FUN_0051f690();
                FUN_0051eff0();
                DAT_0064745c = 0xffff;
                DAT_0065123c = 0;
            }
        }
        if ((session_type == 4) && ((&DAT_0067db2b)[0] == 0)) {
            DAT_0065123c = 0;
            FUN_0051eff0();
        }
        if ((session_type == 2) && (DAT_0067db2b == 0)) {
            DAT_0065123c = 0;
        }
        DAT_0066d254 = 0;
    }
    FUN_0050b040(1);
    race_flags = race_flags | 0x100;
    race_flags = race_flags | 0x200;
    if ((network_mode != 0) && ((race_flags & 8) == 0)) {
        if (network_player == 0) {
            if ((network_mode == 99) || (network_mode == 1)) {
                start_page_timer((void *)FUN_0048b2a0, 4);
            }
            else {
                start_page_timer((void *)FUN_0048b2a0, 5);
            }
        }
        else {
        }
    }
    else {
        start_page_timer((void *)FUN_0048b2a0, 10);
    }
    FUN_004823f0(0, 1);
}
