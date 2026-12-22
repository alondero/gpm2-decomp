// MATCH: exact
// Oracle function at virtual address 0x0040a840.

extern short DAT_006ba6e8;
extern short DAT_006ba6ea;
extern short DAT_006ba6ec;
extern short DAT_006ba6ee;
extern char DAT_006dc700;
extern char DAT_006e89ef;
extern char DAT_006e8ef0;
extern int DAT_00715078;
extern int DAT_00715404;
extern int _DAT_00715400;
int FUN_0040adf0(void);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040a840(void)
{
    FUN_0040adf0();
    FUN_0044d670((int)DAT_006ba6e8, (int)DAT_006ba6ea, (int)DAT_006ba6ec - (int)DAT_006ba6e8,
        (int)DAT_006ba6ee - (int)DAT_006ba6ea);
    DAT_006ba6e8 = 0xffff;
    DAT_006ba6ec = 0xffff;
    DAT_006ba6ea = 0xffff;
    DAT_006ba6ee = 0xffff;
    DAT_006e8ef0 = DAT_006e89ef;
    DAT_006dc700 = 1;
    _DAT_00715400 = 1;
    DAT_00715404 = 9999;
    DAT_00715078 = 0;
}
