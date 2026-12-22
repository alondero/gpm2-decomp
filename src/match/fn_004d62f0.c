// MATCH: exact
// Oracle function at virtual address 0x004d62f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_players;
int restore_screen(void);
int FUN_004d6340(void);
int FUN_004d64d0(int param_1, unsigned char param_2);

void FUN_004d62f0(void)
{
    int i;

    restore_screen();
    for (i = 0; i < network_players; i = i + 1) {
        FUN_004d64d0(i, 0);
    }
    FUN_004d6340(0);
}
