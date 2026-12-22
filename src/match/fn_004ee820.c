// MATCH: exact
// Oracle function at virtual address 0x004ee820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int read_movie(LPVOID buffer, int size);

int FUN_004ee820(int *param_1, unsigned int param_2)
{
    unsigned int the_position;
    unsigned int the_chunk;
    int the_result;

    the_position = *param_1;
    while (param_2 != 0) {
        the_chunk = param_2 < 0xfff0 ? param_2 : 0xfff0;
        the_result = read_movie(the_position, the_chunk);
        if (the_result < 0) {
            return the_result;
        }
        the_position += the_chunk;
        param_2 -= the_chunk;
    }
    return 0;
}
