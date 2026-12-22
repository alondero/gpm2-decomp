// MATCH: exact
// Oracle function at virtual address 0x004b39b0.

extern int restart_sound;
extern int current_music;
extern unsigned short game_options;
extern int main_window;
void FUN_004b3770();

void FUN_004b39b0()
{
    restart_sound = 0;
    current_music = 0;
    if ((game_options & 1) != 0) {
        FUN_004b3770(0, main_window, "none");
    }
}
