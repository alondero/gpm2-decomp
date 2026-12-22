// MATCH: exact
// Oracle function at virtual address 0x004b3a00.

extern int DAT_0061b250;
extern int restart_sound;
int stop_music_device();
int pause_for_sound();
int strcpy();

void stop_all_music()
{
    restart_sound = 0;
    DAT_0061b250 = 0;
    strcpy("none", "none");
    stop_music_device();
    pause_for_sound("terminate_music");
}
