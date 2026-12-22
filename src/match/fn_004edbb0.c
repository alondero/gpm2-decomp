// MATCH: exact
// Oracle function at virtual address 0x004edbb0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern unsigned int movie_file;
extern unsigned char media_folder;
int stop_movie(int run_callback);
unsigned int open_movie_file(LPCSTR name);
unsigned int read_movie(LPVOID buffer, int size);
int strcat();
int strcpy();

int open_movie(int buffer, char *text)
{
    char the_text [200];
    int result;

    result = open_movie_file(text);
    if (result < 0) {
        strcpy(the_text, &media_folder);
        strcat(the_text, text);
        text = the_text;
        result = open_movie_file(text);
    }
    if (result >= 0) {
        result = read_movie(buffer, 0x80);
        if (result >= 0) {
            *(char **)(buffer + 0x84) = text;
            if (*(unsigned short *)(buffer + 4) == 0xaf12) {
                *(int *)(buffer + 0x10) = (*(int *)(buffer + 0x10) * 1000) / 0x46;
                _llseek(movie_file, *(LONG *)(buffer + 0x50), 0);
                return 0;
            }
            if (*(unsigned short *)(buffer + 4) == 0xaf11) {
                *(unsigned int *)(buffer + 0x50) = 0x80;
                *(int *)(buffer + 0x10) = (*(int *)(buffer + 0x10) * 1000) / 0x46;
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
