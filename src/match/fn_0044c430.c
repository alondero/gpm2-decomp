// MATCH: exact
// Oracle function at virtual address 0x0044c430.

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069cba4;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_0044c430(void)
{
    unsigned int local_c;
    unsigned int local_8;

    local_c = 0;
    FUN_00411340(0);
    FUN_0044ad40(3, 0xf, 1);
    for (; (int)local_c < 0xd; local_c = local_c + 1) {
        local_8 = 0xb;
        if ((&DAT_0069c994)[0] == local_c) {
            local_8 = 0xdc;
        }
        if (DAT_0069cba4 == local_c) {
            local_8 = 0xe0;
        }
        FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[local_c * 0xe78] * 0x14, 0x16,
            local_c * 0x11 + 0x1e, 0, local_8);
    }
}
