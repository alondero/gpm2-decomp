// MATCH: exact
// Oracle function at virtual address 0x0043bb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void limit_colour_map(LPCSTR name)
{
    unsigned char bytes_2[256];
    HFILE handle_2;
    unsigned int this_loop;

    handle_2 = _lopen(name, 0);
    _lread(handle_2, bytes_2, 0x100);
    _lclose(handle_2);
    for (this_loop = 0; this_loop < 0x100; this_loop = this_loop + 1) {
        if ((bytes_2[this_loop] < 10) || (0xf5 <= bytes_2[this_loop])) {
            bytes_2[this_loop] = 0x12;
        }
    }
    handle_2 = _lcreat(name, 0);
    _lwrite(handle_2, (LPCCH)bytes_2, 0x100);
    _lclose(handle_2);
}
