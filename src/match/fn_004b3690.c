// MATCH: exact
// Oracle function at virtual address 0x004b3690.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
typedef DWORD MCIERROR;
#undef strcat
#undef strcpy

extern unsigned short game_options;
extern unsigned int main_window;
extern unsigned char media_folder;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern char s_gpm2_wal__0071946c[];
extern char s_gpm2_wav__00719460[];
MCIERROR play_with_mci(unsigned char flags, unsigned int handle, unsigned int param_3);
int strcat();
int strcpy();

void play_wave_file(unsigned int param_1, LPCSTR name)
{
    char text [100];
    HFILE file;

    file = _lopen(name, 0);
    if (file == -1) {
        strcpy(text, &media_folder);
        text[3] = 0;
        if ((game_options & 2) != 0) {
            strcat(text, s_gpm2_wav__00719460);
        }
        else {
            strcat(text, s_gpm2_wal__0071946c);
        }
    }
    else {
        text[0] = 0;
    }
    _lclose(file);
    strcat(text, name);
    strcpy(&DAT_007192c0, text);
    strcpy(&DAT_007191f8, text);
    play_with_mci(0, main_window, text);
    return;
}
