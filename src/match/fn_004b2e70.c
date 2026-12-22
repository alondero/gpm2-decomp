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
extern unsigned int restart_sound;
extern unsigned short game_options;
extern unsigned int main_window;
extern unsigned int wanted_music;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern unsigned int _DAT_005cb114;
extern char s_end_of_play_speech_007193c0[];
unsigned int FUN_004b2f80(unsigned int tune, char *text, unsigned int param_3);
int stop_wave(void);
int pause_for_sound(void);
int __stdcall sndPlaySoundA(int, int);
int strcpy();

void play_speech(int tune, int param_2)
{
    char text [100];

    if ((game_options & 0x100) != 0) {
        if (((tune == current_music) && (restart_sound == 0)) && (param_2 != -1)) {
            return;
        }
        if ((char)FUN_004b2f80(tune, &commentary_text, param_2) == 1) {
            strcpy(text, &commentary_text);
            strcpy(&DAT_007192c0, text);
            strcpy(&DAT_007191f8, text);
            DAT_0061b254 = 0;
            wanted_music = DAT_0061b248;
            SetTimer(main_window, 0x47, 100, (TIMERPROC)0x0);
            restart_sound = 0;
            stop_wave();
            _DAT_005cb114 = _DAT_005cb114 - 9;
            sndPlaySoundA(&DAT_005cb0e0, 7);
        }
        current_music = tune;
    }
    else {
        restart_sound = 0;
    }
    pause_for_sound(s_end_of_play_speech_007193c0);
}
