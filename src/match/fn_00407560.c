// MATCH: exact
// Oracle function at virtual address 0x00407560.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int FUN_00407560(unsigned int param_1, unsigned int param_2)
{
    if ((param_1 & 0x4000) != 0) {
        if ((param_1 & 0xffffbfff) == param_2) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else {
        if ((int)VkKeyScanA((CHAR)param_1) == param_2) {
            return 1;
        }
        else {
            return 0;
        }
    }
}
