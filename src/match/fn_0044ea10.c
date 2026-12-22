// MATCH: exact
// Oracle function at virtual address 0x0044ea10.

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00717630;
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);

void FUN_0044ea10(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5)
{
    FUN_0044e240(param_1, &DAT_00717630, param_2, param_3, 0, 0, 0, 0, 4);
    *(unsigned int *)(&DAT_00692f74 + (DAT_0071760c - 1) * 0x40) = param_2;
    *(unsigned int *)(&DAT_00692f78 + (DAT_0071760c - 1) * 0x40) = param_3;
    *(unsigned int *)(&DAT_00692f7c + (DAT_0071760c - 1) * 0x40) = param_4;
    *(unsigned int *)(&DAT_00692f80 + (DAT_0071760c - 1) * 0x40) = param_5;
}
