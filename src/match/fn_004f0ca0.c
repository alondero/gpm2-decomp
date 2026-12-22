// MATCH: exact
// Oracle function at virtual address 0x004f0ca0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf

extern int DAT_0069c998;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd500;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
unsigned int FUN_004f0f30(int param_1, int param_2);
int atoi();
int sprintf();

void FUN_004f0ca0(int param_1)
{
    struct {
        int hidden;
        char buffer[232];
        int value;
    } local_f0;

    if (param_1 != 0) {
        FUN_00409ad0(DAT_006e8eec + 0x12, DAT_006be744 + 0xab, 0xc3, 0x10, 0x700);
    }
    local_f0.value = FUN_004f0f30(DAT_0069c998, atoi(&(&DAT_006dd500)[200]));
    LoadStringA(DAT_006f7348, 0x3aa7, &DAT_006dace0, 0xff);
    local_f0.hidden = (int)&DAT_006dace0;
    sprintf(local_f0.buffer, local_f0.hidden, FUN_004a6370(local_f0.value));
    FUN_00406de0(local_f0.buffer, 0x12, 0xab, 0, 0xdc);
    if (param_1 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0x12, DAT_006be744 + 0xab, 0xc3, 0x10);
    }
}
