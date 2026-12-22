// MATCH: exact
// Oracle function at virtual address 0x0046f430.

extern unsigned int DAT_006803c4;
extern unsigned char DAT_006dd500;
extern unsigned char DAT_006e573c;
extern unsigned int DAT_00715090;
extern unsigned int DAT_00717ca4;
int FUN_0046f210(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0046f430(int param_1)
{
    DAT_006803c4 = 0;
    DAT_00717ca4 = DAT_00715090;
    FUN_0046f210(param_1, *(unsigned int *)(&DAT_006e573c + param_1 * 0x40),
        &DAT_006dd500 + param_1 * 0x32, DAT_006803c4 | 2);
}
