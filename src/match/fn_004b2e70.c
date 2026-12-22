// MATCH: exact
// Oracle function at virtual address 0x004b2e70.

#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcpy

extern unsigned int current_music;
extern unsigned char commentary_text;
extern unsigned char DAT_005cb0e0;
extern unsigned int DAT_0061b248;
extern unsigned int DAT_0061b254;
extern unsigned int DAT_0061b258;
extern unsigned short game_options;
extern unsigned int main_window;
extern unsigned int DAT_007191ec;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern unsigned int _DAT_005cb114;
extern char s_end_of_play_speech_007193c0[];
unsigned int FUN_004b2f80(unsigned int param_1, char *param_2, unsigned int param_3);
int FUN_004b38b0(void);
int FUN_004b81e0(void);
int __stdcall sndPlaySoundA(int, int);
int strcpy();

void FUN_004b2e70(int param_1, int param_2)
{
    char local_68 [100];

    if ((game_options & 0x100) != 0) {
        if (((param_1 == current_music) && (DAT_0061b258 == 0)) && (param_2 != -1)) {
            return;
        }
        if ((char)FUN_004b2f80(param_1, &commentary_text, param_2) == 1) {
            strcpy(local_68, &commentary_text);
            strcpy(&DAT_007192c0, local_68);
            strcpy(&DAT_007191f8, local_68);
            DAT_0061b254 = 0;
            DAT_007191ec = DAT_0061b248;
            SetTimer(main_window, 0x47, 100, (TIMERPROC)0x0);
            DAT_0061b258 = 0;
            FUN_004b38b0();
            _DAT_005cb114 = _DAT_005cb114 - 9;
            sndPlaySoundA(&DAT_005cb0e0, 7);
        }
        current_music = param_1;
    }
    else {
        DAT_0061b258 = 0;
    }
    FUN_004b81e0(s_end_of_play_speech_007193c0);
}
