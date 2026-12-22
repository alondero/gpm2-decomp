// MATCH: exact
// Oracle function at virtual address 0x004b39b0.

extern char sound_after_speech[];
extern int restart_sound;
extern int current_music;
extern unsigned short game_options;
extern int main_window;
void play_with_mci();

void play_no_music()
{
    restart_sound = 0;
    current_music = 0;
    if ((game_options & 1) != 0) {
        play_with_mci(0, main_window, sound_after_speech);
    }
}
