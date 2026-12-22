// MATCH: exact
// Oracle function at virtual address 0x0040ad20.

extern char DAT_00715074;
extern int DAT_00715408;
unsigned int FUN_00409c50(void);
int FUN_00409cf0(char param_1);
int FUN_0040ac00(void);
int FUN_0040adf0(void);
int FUN_0040ae50(int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040ad20(void)
{
    int iVar1;

    DAT_00715408 = FUN_0040ac00();
    FUN_0040ae50(DAT_00715408);
    if (DAT_00715408 == 9999) {
        iVar1 = FUN_00409c50();
        if ((iVar1 != 0) && (DAT_00715074 != iVar1)) {
            FUN_0040adf0();
            FUN_0044d670(0, 0x14, 0x280, 0x10e);
            FUN_00409cf0(iVar1);
        }
    }
}
