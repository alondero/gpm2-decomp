// MATCH: exact
// Oracle function at virtual address 0x00411ac0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_mode;
extern unsigned char DAT_006dc700;
extern unsigned int main_window;
extern unsigned int DAT_0071b944;
int FUN_004103e0(void);
int FUN_004118c0(int param_1);
int play_silence(void);
int FUN_0050a830(void);

void FUN_00411ac0(void)
{
    if (FUN_004103e0() == 1) {
        play_silence();
        if ((DAT_0071b944 == 0) && (network_mode == 1)) {
            DestroyWindow(main_window);
        }
        else if (network_mode != 0) {
            FUN_0050a830();
            FUN_004118c0(1);
        }
        else {
            DestroyWindow(main_window);
        }
    }
    else {
        DAT_006dc700 = 1;
    }
}
