// MATCH: exact
// Oracle function at virtual address 0x004ee7d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int unused_1;
extern unsigned int movie_file;

unsigned int read_movie(LPVOID buffer, int size)
{
    long the_result;
    int the_length;

    the_length = size;
    the_result = _hread(movie_file, buffer, the_length);
    if (the_result != the_length) {
        return 0xfffffffa;
    }
    else {
        return 0;
    }
}
