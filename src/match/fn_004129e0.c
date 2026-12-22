// MATCH: exact
// Oracle function at virtual address 0x004129e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef struct { unsigned int values[4]; } rectangle_004129e0;
extern rectangle_004129e0 DAT_006b7600;
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);

void FUN_004129e0(unsigned int param_1, unsigned int *param_2, unsigned int param_3)
{
    DAT_006b7600 = *(rectangle_004129e0 *)param_2;
    load_page_picture(param_1, 0, 0, 0x280, 0x1cc, param_3 | 0x200);
    return;
}
