// MATCH: exact
// Oracle function at virtual address 0x0046f310.

extern unsigned int DAT_006803a0;
extern unsigned int DAT_006803a4;
extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned int DAT_006803bc;
extern unsigned char DAT_006803c8;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned int DAT_006e572c;
extern unsigned char DAT_006e5730;
extern unsigned char DAT_006e5744;
int FUN_00470430(char *param_1, unsigned int param_2);

void FUN_0046f310(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    DAT_006803a0 = (&DAT_006e5724)[param_1 * 0x10];
    DAT_006803a4 = (&DAT_006e5728)[param_1 * 0x10];
    DAT_006803a8 = (&DAT_006e572c)[param_1 * 0x10];
    DAT_006803ac = *(unsigned int *)(&DAT_006e5730 + param_1 * 0x40);
    DAT_006803b0 = DAT_006803a0 + 5;
    DAT_006803b4 = *(unsigned int *)(&DAT_006e5744 + param_1 * 0x40);
    DAT_006803bc = param_2;
    DAT_006803c8 = 0;
    FUN_00470430(param_3, param_4);
}
