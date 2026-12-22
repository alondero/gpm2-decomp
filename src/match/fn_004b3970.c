// MATCH: exact
// Oracle function at virtual address 0x004b3970.

extern unsigned short music_device;
extern char music_is_paused;
int __stdcall mciSendCommandA(int, int, int, int);

void resume_music()
{
    if (music_device != 0) {
        mciSendCommandA(music_device, 0x855, 2, 0);
        music_is_paused = 0;
    }
}
