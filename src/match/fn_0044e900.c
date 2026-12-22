// MATCH: exact
// Oracle function at virtual address 0x0044e900.

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_0071762c;
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);

void FUN_0044e900(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5)
{
    FUN_0044e240(param_1, &DAT_0071762c, param_2, param_3, 0, 0, 0, 0, param_5 | 4);
    *(int *)(&DAT_00692f7c + (DAT_0071760c - 1) * 0x40) =
        *(int *)(&DAT_00692f74 + (DAT_0071760c - 1) * 0x40) + param_4 * 0x20;
    *(int *)(&DAT_00692f80 + (DAT_0071760c - 1) * 0x40) =
        *(int *)(&DAT_00692f78 + (DAT_0071760c - 1) * 0x40) + 0x20;
}
