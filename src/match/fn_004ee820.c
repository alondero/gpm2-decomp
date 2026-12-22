// MATCH: exact
// Oracle function at virtual address 0x004ee820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int FUN_004ee7d0(LPVOID param_1, int param_2);

int FUN_004ee820(int *param_1, unsigned int param_2)
{
    struct {
        int result;
        unsigned int chunk;
        unsigned int position;
    } local;

    local.position = *param_1;
    while (param_2 != 0) {
        local.chunk = param_2 < 0xfff0 ? param_2 : 0xfff0;
        local.result = FUN_004ee7d0(local.position, local.chunk);
        if (local.result < 0) {
            return local.result;
        }
        local.position += local.chunk;
        param_2 -= local.chunk;
    }
    return 0;
}
