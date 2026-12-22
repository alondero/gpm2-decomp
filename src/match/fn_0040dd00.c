// MATCH: exact
// Oracle function at virtual address 0x0040dd00.

extern unsigned char DAT_006b9560;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040dd00(unsigned int param_1, int param_2, int param_3)
{
    FUN_00427b70(DAT_006e8eec + 0xb4, param_2 * 0x30 + 0x1e + DAT_006be744, 0x28, 0x24, 0xe);
    FUN_004091c0(param_1, DAT_006e8eec + 0xb4, param_2 * 0x30 + 0x1e + DAT_006be744, 0x28, 0x24,
        &DAT_006b9560);
    if (param_3 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0xb4, param_2 * 0x30 + 0x1e + DAT_006be744, 0x28, 0x24);
    }
}
