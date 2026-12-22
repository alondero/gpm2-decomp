// MATCH: exact
// Oracle function at virtual address 0x004b3460.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
#undef strcmp

extern int DAT_005cb0dc;
extern char DAT_005f3190;
extern int DAT_0061b24c;
extern char DAT_007191f0;
extern char s_GPM2MICP_INI_007193f0[];
extern char s_GPM_INSTALL_00719410[];
extern char s_LEVEL_00719408[];
extern char s_MINIMAL_00719400[];
extern char s_MINIMAL_0071941c[];
extern char s_mix_wav_007193e8[];
int strcmp();

char FUN_004b3460(void)
{
    char this_profile[50];
    int the_filename;
    int the_handle;

    the_filename = (int)s_mix_wav_007193e8;
    the_handle = _lopen(the_filename, 0);
    if (the_handle == -1) {
        return 0;
    }
    _hread(the_handle, &DAT_005f3190, 0x38);
    DAT_005cb0dc = (int)&DAT_005f3190;
    DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x2c);
    _hread(the_handle, &DAT_005f3190, DAT_0061b24c);
    _lclose(the_handle);
    GetPrivateProfileStringA
        (s_GPM_INSTALL_00719410, s_LEVEL_00719408, s_MINIMAL_00719400, this_profile, 0x32,
        s_GPM2MICP_INI_007193f0);
    DAT_007191f0 = 1;
    if (strcmp(this_profile, s_MINIMAL_0071941c) == 0) {
        DAT_007191f0 = 0;
    }
    return 1;
}
