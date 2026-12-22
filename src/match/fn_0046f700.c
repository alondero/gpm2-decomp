// MATCH: exact
// Oracle function at virtual address 0x0046f700.

extern int DAT_006be730;
extern int DAT_006be734;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern char DAT_006e575c;
extern int DAT_00715090;
extern int DAT_00717ca4;
int FUN_0046f430(int param_1);

void FUN_0046f700(int param_1, int param_2)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = DAT_006be730;
    uVar2 = DAT_006be734;
    if (param_2 + 1 == DAT_00717ca4) {
        DAT_00717ca4 = param_1;
    }
    while (((&DAT_006e575c)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (param_2 + 1 == DAT_00717ca4) {
            DAT_00717ca4 = param_1;
        }
    }
    DAT_00715090 = DAT_00717ca4;
    DAT_006be730 = (&DAT_006e5724)[DAT_00717ca4 * 0x10] + 2;
    DAT_006be734 = (&DAT_006e5728)[DAT_00717ca4 * 0x10] + 2;
    FUN_0046f430(DAT_00717ca4);
    DAT_006be730 = uVar1;
    DAT_006be734 = uVar2;
}
