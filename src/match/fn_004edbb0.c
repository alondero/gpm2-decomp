// MATCH: exact
// Oracle function at virtual address 0x004edbb0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned int DAT_005b03e4;
extern unsigned char media_folder;
int stop_movie(int run_callback);
unsigned int FUN_004ee790(LPCSTR name);
unsigned int FUN_004ee7d0(LPVOID param_1, int param_2);
int strcat();
int strcpy();

int FUN_004edbb0(int param_1, char *text)
{
    char the_text [200];
    int result;

    result = FUN_004ee790(text);
    if (result < 0) {
        strcpy(the_text, &media_folder);
        strcat(the_text, text);
        text = the_text;
        result = FUN_004ee790(text);
    }
    if (result >= 0) {
        result = FUN_004ee7d0(param_1, 0x80);
        if (result >= 0) {
            *(char **)(param_1 + 0x84) = text;
            if (*(unsigned short *)(param_1 + 4) == 0xaf12) {
                *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
                _llseek(DAT_005b03e4, *(LONG *)(param_1 + 0x50), 0);
                return 0;
            }
            if (*(unsigned short *)(param_1 + 4) == 0xaf11) {
                *(unsigned int *)(param_1 + 0x50) = 0x80;
                *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) * 1000) / 0x46;
                return 0;
            }
            else {
                result = -2;
            }
        }
        stop_movie(1);
    }
    return result;
}
