// MATCH: exact
// Oracle function at virtual address 0x0046f290.

extern unsigned int DAT_006803c0;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
int FUN_0046f8b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void FUN_0046f290(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    FUN_0046f8b0(*(unsigned int *)(&DAT_00692f74 + param_1 * 0x40),
        *(unsigned int *)(&DAT_00692f78 + param_1 * 0x40),
        *(unsigned int *)(&DAT_00692f7c + param_1 * 0x40),
        *(unsigned int *)(&DAT_00692f80 + param_1 * 0x40),
        *(unsigned int *)(&DAT_00692f94 + param_1 * 0x40), param_2, param_3,
        *(unsigned int *)(&DAT_00692f90 + param_1 * 0x40) | param_4);
    DAT_006803c0 = param_1;
}
