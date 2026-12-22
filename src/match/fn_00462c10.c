// MATCH: exact
// Oracle function at virtual address 0x00462c10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069ee9c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int sprintf();

void FUN_00462c10(unsigned int param_1)
{
    struct {
        int address;
        int value;
        char buffer[100];
    } local_6c;

    local_6c.value = (int)*(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78);
    FUN_00476150(0x14, 0x7c, 100, 0x10, 100 - *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78), 100, 4);
    LoadStringA(DAT_006f7348, 0x1d80, &DAT_006dace0, 0xff);
    local_6c.address = (int)&DAT_006dace0;
    sprintf(local_6c.buffer, local_6c.address, 100 - local_6c.value, local_6c.value);
    FUN_004433b0(local_6c.buffer, 0x14, 0x69, 200, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x14, 0x69, 200, 0x29);
    }
}
