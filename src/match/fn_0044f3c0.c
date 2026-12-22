// MATCH: exact
// Oracle function at virtual address 0x0044f3c0.

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00695f20;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0044f3c0(int param_1, char param_2, int param_3)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = *(unsigned int *)(&DAT_00692f74 + param_1 * 0x40);
    uVar2 = *(unsigned int *)(&DAT_00692f78 + param_1 * 0x40);
    if (param_1 != 0) {
        if ((param_2 & 0x40) == 0x40) {
            FUN_004091c0(0, uVar1, uVar2, 0x3c, 0x2c, &DAT_00695f20);
        }
        else {
            FUN_004091c0(1, uVar1, uVar2, 0x3c, 0x2c, &DAT_00695f20);
        }
        if (param_3 != 0) {
            FUN_0044d6a0(uVar1, uVar2, 0x3c, 0x2c);
        }
    }
}
