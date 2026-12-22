// MATCH: exact
// Oracle function at virtual address 0x004eeb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned char DAT_0071b244;
extern char s_flis_intro_fli_0071b24c[];
extern char s_rintrolo_wav_0071b234[];
int no_key_action(void);
int fade_to_black(code *param_1);
unsigned int FUN_004b3e90(LPCSTR param_1, unsigned int param_2);
unsigned int FUN_004ed300(char *param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_004eebf0(void);

void FUN_004eeb90(void)
{
    fade_to_black(no_key_action);
    FUN_004b3e90(s_rintrolo_wav_0071b234, 1);
    if (FUN_004ed300(s_flis_intro_fli_0071b24c, &DAT_0071b244, 10, 0x136, 0x82, 2, FUN_004eebf0) == 0) {
        FUN_004eebf0();
    }
}
