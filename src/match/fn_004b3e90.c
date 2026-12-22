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
extern unsigned char DAT_00715008;
extern unsigned char DAT_007194c0;
int __stdcall sndPlaySoundA(int, int);
int strcat();
int strcpy();

unsigned int FUN_004b3e90(LPCSTR param_1, unsigned int param_2)
{
    char local_6c [100];
    HFILE local_8;

    if ((game_options & 1) != 0) {
        local_8 = _lopen(param_1, 0);
        if (local_8 == -1) {
            strcpy(local_6c, &DAT_00715008);
            strcat(local_6c, &DAT_007194c0);
            strcat(local_6c, param_1);
            local_8 = _lopen(local_6c, 0);
            if (local_8 == -1) {
                return 0;
            }
        }
        else {
            strcpy(local_6c, param_1);
        }
        _lclose(local_8);
        sndPlaySoundA(local_6c, param_2 | 2);
        return 1;
    }
    else {
        return 0;
    }
}
