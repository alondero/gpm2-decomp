// MATCH: exact
// Oracle function at virtual address 0x0040d6a0.

extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006daf00;
extern short DAT_006dc7e0;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040d6a0(int param_1)
{
    FUN_00427b70(0x14, 0x19d, 200, 0x24, 0xb);
    FUN_0040d810(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14, 0x19, 0x1a4,
        10, 200, 0);
    FUN_004091c0(0, 0x14, 0x181, 0x20, 0x20, &DAT_006daf00);
    if ((param_1 & 4) == 0) {
        FUN_0044d6a0(0x14, 0x1a4, 200, 0x24);
        FUN_0044d6a0(0x14, 0x181, 0x20, 0x20);
    }
}
