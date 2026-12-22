// MATCH: exact
// Oracle function at virtual address 0x00407560.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int FUN_00407560(unsigned int key, unsigned int param_2)
{
    if ((key & 0x4000) != 0) {
        if ((key & 0xffffbfff) == param_2) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else {
        if ((int)VkKeyScanA((CHAR)key) == param_2) {
            return 1;
        }
        else {
            return 0;
        }
    }
}
