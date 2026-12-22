// MATCH: exact
// Oracle function at virtual address 0x004faff0.

extern unsigned char DAT_0066d188;
extern char DAT_00690a10;
extern char DAT_0069ec0c;
extern short DAT_006dc7e0;
extern char DAT_0071b600;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_004fb250(int param_1);
int sprintf();

void FUN_004faff0(char param_1)
{
    if (param_1 != -1) {
        (&DAT_0069ec0c)[DAT_006dc7e0 * 0xe78] = param_1;
        FUN_004fb250(1);
        if (param_1 == 4) {
            sprintf((char *)&DAT_00690a10 + 0x1c2, &DAT_0071b600, (unsigned int)DAT_0066d188);
            FUN_0044eb90(9, 0);
        }
    }
}
