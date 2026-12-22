// MATCH: exact
// Oracle function at virtual address 0x004ee240.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int movie_file;
extern unsigned int movie;
unsigned int read_movie(LPVOID buffer, int size);

int skip_first_movie_frame(void)
{
    int result;
    int buffer [4];

    _llseek(movie_file, *(LONG *)(movie + 0x50), 0);
    result = read_movie(buffer, 0x10);
    if (result < 0) {
        return result;
    }
    *(int *)(movie + 0x54) = *(int *)(movie + 0x50) + buffer[0];
    return 0;
}
