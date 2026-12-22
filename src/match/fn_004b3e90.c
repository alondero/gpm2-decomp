// MATCH: exact
// Oracle function at virtual address 0x004b3e90.

#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcat
#undef strcpy

extern unsigned short game_options;
extern unsigned char media_folder;
extern unsigned char DAT_007194c0;
int __stdcall sndPlaySoundA(int, int);
int strcat();
int strcpy();

unsigned int FUN_004b3e90(LPCSTR name, unsigned int param_2)
{
    char the_name [100];
    HFILE file;

    if ((game_options & 1) != 0) {
        file = _lopen(name, 0);
        if (file == -1) {
            strcpy(the_name, &media_folder);
            strcat(the_name, &DAT_007194c0);
            strcat(the_name, name);
            file = _lopen(the_name, 0);
            if (file == -1) {
                return 0;
            }
        }
        else {
            strcpy(the_name, name);
        }
        _lclose(file);
        sndPlaySoundA(the_name, param_2 | 2);
        return 1;
    }
    else {
        return 0;
    }
}
