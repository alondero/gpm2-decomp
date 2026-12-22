// MATCH: exact
// Oracle function at virtual address 0x00427c90.

int FUN_00408b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4);
unsigned int FUN_00427d10(unsigned char param_1);

void FUN_00427c90(char *param_1, int param_2, int param_3)
{
    unsigned char bVar1;
    int iVar2;

    iVar2 = param_2;
    while ((bVar1 = *param_1++) != 0) {
        if (bVar1 == 0x7e) {
            param_2 = iVar2;
            param_3 = param_3 + 0x10;
            continue;
        }
        FUN_00408b00(bVar1 - 0x20, param_2, param_3, 8);
        param_2 = param_2 + FUN_00427d10(bVar1);
    }
}
