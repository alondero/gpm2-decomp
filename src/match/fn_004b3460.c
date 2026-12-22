// MATCH: exact
// Oracle function at virtual address 0x004b3460.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
#undef strcmp

extern int speech_header;
extern char mixer_wave;
extern int speech_data_length;
extern char mixer_loaded;
extern char s_mix_wav_007193e8[];
int strcmp();

char load_mixer(void)
{
    char this_profile[50];
    int the_filename;
    int the_handle;

    the_filename = (int)s_mix_wav_007193e8;
    the_handle = _lopen(the_filename, 0);
    if (the_handle == -1) {
        return 0;
    }
    _hread(the_handle, &mixer_wave, 0x38);
    speech_header = (int)&mixer_wave;
    speech_data_length = *(int *)(speech_header + 0x2c);
    _hread(the_handle, &mixer_wave, speech_data_length);
    _lclose(the_handle);
    GetPrivateProfileStringA
        ("GPM_INSTALL", "LEVEL", "MINIMAL", this_profile, 0x32,
        "GPM2MICP.INI");
    mixer_loaded = 1;
    if (strcmp(this_profile, "MINIMAL") == 0) {
        mixer_loaded = 0;
    }
    return 1;
}
