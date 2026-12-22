// MATCH: exact
// Oracle function at virtual address 0x004b3530.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern unsigned int current_music;
extern unsigned int restart_sound;
extern unsigned short game_options;
extern unsigned char text_buffer;
extern unsigned int app_instance;
int play_wave_file(unsigned int unused_flag, LPCSTR name);
int pause_for_sound(void);
int strcpy();

void play_music(int tune)
{
    int the_text;
    char text [20];

    tune = tune > 0 ? tune : 0;
    if ((game_options & 1) != 0) {
        if ((tune == current_music) && (restart_sound == 0)) {
            pause_for_sound("play_music_sample: early exit");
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
    pause_for_sound("end play_music_sample");
}
