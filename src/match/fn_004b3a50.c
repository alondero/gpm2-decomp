// MATCH: exact
// Oracle function at virtual address 0x004b3a50.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
typedef DWORD MCIERROR;
#undef strcmp

extern int current_music;
extern int DAT_0061b23c;
extern int DAT_0061b250;
extern int DAT_0061b258;
extern int DAT_0061b25c;
extern int main_window;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern unsigned char DAT_007194a0;
int FUN_004810e0(void);
int play_music(int param_1);
int FUN_004b3690(unsigned int param_1, LPCSTR param_2);
MCIERROR FUN_004b3770(unsigned char param_1, unsigned int param_2, unsigned int param_3);
int FUN_004b38b0(void);
int strcmp();

void FUN_004b3a50(void)
{
    char *local_4;

    if (DAT_0061b23c != 0) {
    }
    else {
        if (DAT_0061b250 == 1) {
            local_4 = (char *)&DAT_007192c0 + 0xb;
            FUN_004b3690(1, local_4);
        }
        else if (DAT_0061b258 == 1) {
            if (strcmp(&DAT_007191f8, &DAT_007194a0) != 0) {
                if ((current_music == 0x24) || (current_music == 0x25)) {
                    play_music(0x23, 0);
                }
                else if ((current_music >= 0x12) && (current_music <= 0x21)) {
                    play_music(0x22, 0);
                }
                else if (current_music == 0x26) {
                    FUN_004810e0();
                }
                else if (current_music == 1) {
                    FUN_004b38b0();
                }
                else {
                    local_4 = (char *)&DAT_007191f8 + 0xb;
                    play_music(current_music + 1, 9);
                }
            }
        }
        else {
            FUN_004b38b0();
        }
        if (DAT_0061b25c == current_music) {
            FUN_004b3770(0, main_window, &DAT_007191f8);
        }
    }
}
