// MATCH: exact
// Oracle function at virtual address 0x004b3530.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int current_music;
extern unsigned int restart_sound;
extern unsigned short game_options;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_end_play_music_sample_00719448[];
extern char s_play_music_sample__early_exit_00719428[];
int play_wave_file(unsigned int param_1, LPCSTR name);
int pause_for_sound(void);
int strcpy();

void play_music(int tune)
{
    int the_text;
    char text [20];

    tune = tune > 0 ? tune : 0;
    if ((game_options & 1) != 0) {
        if ((tune + 0 == current_music) && (restart_sound == 0)) {
            pause_for_sound(s_play_music_sample__early_exit_00719428);
            return;
        }
        restart_sound = 1;
        LoadStringA(app_instance, tune + 16999, &text_buffer, 0xff);
        the_text = (int)&text_buffer;
        strcpy(text, the_text);
        play_wave_file(0, text);
        current_music = tune;
    }
    else {
        restart_sound = 0;
    }
    pause_for_sound(s_end_play_music_sample_00719448);
}
