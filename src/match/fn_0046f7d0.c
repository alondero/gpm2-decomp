// MATCH: exact
// Oracle function at virtual address 0x0046f7d0.

extern char DAT_00692f74;
extern char DAT_00692f78;
extern unsigned char DAT_00692fac;
extern int DAT_006be730;
extern int DAT_006be734;
extern int DAT_00715078;
extern int DAT_00717610;
extern int DAT_00717ca4;
int FUN_0046f490(int param_1);

void FUN_0046f7d0(int param_1, int param_2)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = DAT_006be730;
    uVar2 = DAT_006be734;
    if (param_2 + 1 == DAT_00717ca4) {
        DAT_00717ca4 = param_1;
    }
    while (((&DAT_00692fac)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (param_2 + 1 == DAT_00717ca4) {
            DAT_00717ca4 = param_1;
        }
    }
    DAT_00717610 = DAT_00717ca4;
    DAT_006be730 = *(int *)(&DAT_00692f74 + DAT_00717ca4 * 0x40) + 2;
    DAT_006be734 = *(int *)(&DAT_00692f78 + DAT_00717ca4 * 0x40) + 2;
    FUN_0046f490(DAT_00717ca4);
    DAT_006be730 = uVar1;
    DAT_006be734 = uVar2;
    DAT_00717610 = 9999;
    DAT_00715078 = 0;
}
