// MATCH: exact
// Oracle function at virtual address 0x00470770.

extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006be730;
extern int DAT_006be734;
extern unsigned char DAT_006e8ef0;
int FUN_0046f490(int param_1);
int FUN_00470100(void);

void FUN_00470770(int param_1)
{
    int uVar1;
    unsigned int uVar2;

    uVar1 = DAT_006be730;
    uVar2 = DAT_006be734;
    DAT_006be730 = DAT_006803a8;
    DAT_006be734 = DAT_006803ac;
    DAT_006e8ef0 = 0xc;
    FUN_0046f490(param_1);
    FUN_00470100();
    DAT_006be730 = uVar1;
    DAT_006be734 = uVar2;
}
