// MATCH: exact
// Oracle function at virtual address 0x004b2de0.

#define WIN32_LEAN_AND_MEAN
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
#undef mciSendCommandA

extern unsigned int DAT_0061b230;
extern unsigned int DAT_0061b23c;
extern unsigned int DAT_0061b258;
extern unsigned short game_options;
extern unsigned short DAT_007191f4;
extern char s_play_fx_sample_007193b0[];
int FUN_004b3690(unsigned int param_1, LPCSTR param_2);
int FUN_004b81e0(void);
int __stdcall mciSendCommandA(int, int, int, int);

void FUN_004b2de0(unsigned int param_1, int param_2)
{
    struct {
        int pad_low;
        int result;
        int command;
        int pad_high;
    } s;

    if ((game_options & 2) != 0) {
        if (DAT_0061b23c != 0) {
            param_2 = 1;
        }
        else {
            param_2 = 0;
        }
        s.command = 2;
        mciSendCommandA((unsigned int)DAT_007191f4, 0x814, 2, 0);
        DAT_0061b230 = s.result;
        DAT_0061b258 = 1;
        FUN_004b81e0(s_play_fx_sample_007193b0);
        FUN_004b3690(param_2, param_1);
    }
}
