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
    struct {
        int handle;
        int filename;
        char profile[50];
    } f;

    f.filename = (int)s_mix_wav_007193e8;
    f.handle = _lopen(f.filename, 0);
    if (f.handle == -1) {
        return 0;
    }
    _hread(f.handle, &DAT_005f3190, 0x38);
    DAT_005cb0dc = (int)&DAT_005f3190;
    DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x2c);
    _hread(f.handle, &DAT_005f3190, DAT_0061b24c);
    _lclose(f.handle);
    GetPrivateProfileStringA
        (s_GPM_INSTALL_00719410, s_LEVEL_00719408, s_MINIMAL_00719400, f.profile, 0x32,
        s_GPM2MICP_INI_007193f0);
    DAT_007191f0 = 1;
    if (strcmp(f.profile, s_MINIMAL_0071941c) == 0) {
        DAT_007191f0 = 0;
    }
    return 1;
}
