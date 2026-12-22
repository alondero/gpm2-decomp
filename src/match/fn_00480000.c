// MATCH: exact
// Oracle function at virtual address 0x00480000.

extern unsigned short DAT_0066e508;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
int FUN_00480090(void);
int FUN_004a8720(void);
int FUN_00518b90(void);

void FUN_00480000(int param_1)
{
    int pp;
    int mm;
    int jj;
    int ww;

    pp = 0;
    ww = 0;
    mm = 0;
    jj = 0;
    if ((param_1 == 4) || (param_1 == 8)) {
        DAT_0066e508 = 0;
    }
    else if (param_1 == 2) {
        DAT_0066e508 = DAT_0066e508 | 8;
    }
    FUN_004a8720();
    FUN_00518b90();
    DAT_006dc704 = DAT_006e8ed0;
    DAT_0069c994 = param_1;
    FUN_00480090();
}
