// MATCH: exact
// Oracle function at virtual address 0x0046f3a0.

extern unsigned int DAT_006803a0;
extern unsigned int DAT_006803a4;
extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned int DAT_006803bc;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned char DAT_00692f94;
int FUN_00470430(char *param_1, unsigned int param_2);

void FUN_0046f3a0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    DAT_006803a0 = *(int *)(&DAT_00692f74 + param_1 * 0x40);
    DAT_006803a4 = *(unsigned int *)(&DAT_00692f78 + param_1 * 0x40);
    DAT_006803a8 = *(unsigned int *)(&DAT_00692f7c + param_1 * 0x40);
    DAT_006803ac = *(unsigned int *)(&DAT_00692f80 + param_1 * 0x40);
    DAT_006803b0 = DAT_006803a0 + 5;
    DAT_006803b4 = *(unsigned int *)(&DAT_00692f94 + param_1 * 0x40);
    DAT_006803bc = param_2;
    DAT_006803c8 = 0;
    FUN_00470430(param_3, param_4);
}
