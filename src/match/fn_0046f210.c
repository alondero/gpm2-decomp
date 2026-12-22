// MATCH: exact
// Oracle function at virtual address 0x0046f210.

extern unsigned int DAT_006803c0;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned int DAT_006e572c;
extern unsigned char DAT_006e5730;
extern unsigned char DAT_006e5740;
extern unsigned char DAT_006e5744;
int FUN_0046f8b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, char *param_7, unsigned int param_8);

void FUN_0046f210(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    FUN_0046f8b0((&DAT_006e5724)[param_1 * 0x10], (&DAT_006e5728)[param_1 * 0x10],
        (&DAT_006e572c)[param_1 * 0x10], *(unsigned int *)(&DAT_006e5730 + param_1 * 0x40),
        *(unsigned int *)(&DAT_006e5744 + param_1 * 0x40), param_2, param_3,
        *(unsigned int *)(&DAT_006e5740 + param_1 * 0x40) | param_4);
    DAT_006803c0 = param_1;
}
