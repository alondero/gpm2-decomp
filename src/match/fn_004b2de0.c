// MATCH: exact
// Oracle function at virtual address 0x004b2de0.

#define WIN32_LEAN_AND_MEAN
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
#undef mciSendCommandA

extern unsigned int DAT_0061b230;
extern unsigned int sound_is_playing;
extern unsigned int restart_sound;
extern unsigned short game_options;
extern unsigned short music_device;
extern char s_play_fx_sample_007193b0[];
int play_wave_file(unsigned int param_1, LPCSTR name);
int pause_for_sound(void);
int __stdcall mciSendCommandA(int, int, int, int);

void play_effect(unsigned int name, int param_2)
{
    int pad_high;
    int command_2;
    int the_result;
    int pad_low;

    if ((game_options & 2) != 0) {
        if (sound_is_playing != 0) {
            param_2 = 1;
        }
        else {
            param_2 = 0;
        }
        command_2 = 2;
        mciSendCommandA((unsigned int)music_device, 0x814, 2, 0);
        DAT_0061b230 = the_result;
        restart_sound = 1;
        pause_for_sound(s_play_fx_sample_007193b0);
        play_wave_file(param_2, name);
    }
}
