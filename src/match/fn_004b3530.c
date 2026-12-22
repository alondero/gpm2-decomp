// MATCH: exact
// Oracle function at virtual address 0x004b3530.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int current_music;
extern unsigned int DAT_0061b258;
extern unsigned short game_options;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_end_play_music_sample_00719448[];
extern char s_play_music_sample__early_exit_00719428[];
int FUN_004b3690(unsigned int param_1, LPCSTR param_2);
int FUN_004b81e0(void);
int strcpy();

void play_music(int param_1)
{
    int ff;
    char local_18 [20];

    param_1 = param_1 > 0 ? param_1 : 0;
    if ((game_options & 1) != 0) {
        if ((param_1 + 0 == current_music) && (DAT_0061b258 == 0)) {
            FUN_004b81e0(s_play_music_sample__early_exit_00719428);
            return;
        }
        DAT_0061b258 = 1;
        LoadStringA(app_instance, param_1 + 16999, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        strcpy(local_18, ff);
        FUN_004b3690(0, local_18);
        current_music = param_1;
    }
    else {
        DAT_0061b258 = 0;
    }
    FUN_004b81e0(s_end_play_music_sample_00719448);
}
