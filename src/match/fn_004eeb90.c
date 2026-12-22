// MATCH: exact
// Oracle function at virtual address 0x004eeb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned char DAT_0071b244;
extern char s_flis_intro_fli_0071b24c[];
extern char s_rintrolo_wav_0071b234[];
int no_key_action(void);
int fade_to_black(code *callback);
unsigned int FUN_004b3e90(LPCSTR name, unsigned int param_2);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int FUN_004eebf0(void);

void FUN_004eeb90(void)
{
    fade_to_black(no_key_action);
    FUN_004b3e90(s_rintrolo_wav_0071b234, 1);
    if (play_movie(s_flis_intro_fli_0071b24c, &DAT_0071b244, 10, 0x136, 0x82, 2, FUN_004eebf0) == 0) {
        FUN_004eebf0();
    }
}
