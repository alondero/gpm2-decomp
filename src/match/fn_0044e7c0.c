// MATCH: exact
// Oracle function at virtual address 0x0044e7c0.

extern unsigned char DAT_00692f88;
extern unsigned int DAT_0071760c;
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);

void FUN_0044e7c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5, unsigned int param_6)
{
    FUN_0044e800(param_1, param_2, param_3, param_4, param_5);
    *(unsigned int *)(&DAT_00692f88 + (DAT_0071760c - 1) * 0x40) = param_6;
}
