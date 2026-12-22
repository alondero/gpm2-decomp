// MATCH: exact
// Oracle function at virtual address 0x0043bb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void FUN_0043bb90(LPCSTR param_1)
{
    struct {
        unsigned int loop;
        unsigned char bytes[256];
        HFILE handle;
    } f;

    f.handle = _lopen(param_1, 0);
    _lread(f.handle, f.bytes, 0x100);
    _lclose(f.handle);
    for (f.loop = 0; f.loop < 0x100; f.loop = f.loop + 1) {
        if ((f.bytes[f.loop] < 10) || (0xf5 <= f.bytes[f.loop])) {
            f.bytes[f.loop] = 0x12;
        }
    }
    f.handle = _lcreat(param_1, 0);
    _lwrite(f.handle, (LPCCH)f.bytes, 0x100);
    _lclose(f.handle);
}
