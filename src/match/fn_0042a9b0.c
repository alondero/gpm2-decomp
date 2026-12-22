// MATCH: exact
// Oracle function at virtual address 0x0042a9b0.

extern unsigned int DAT_0069c994;
extern unsigned int DAT_006b7428;
extern unsigned int DAT_006b7580;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
int FUN_00415ee0(void);
int FUN_00416e90(void);
int FUN_0042a4c0(int param_1, int param_2);
int FUN_0042a680(int param_1);

void FUN_0042a9b0(void)
{
    int iVar1;

    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(4);
        FUN_00415ee0();
        break;
    case 1:
        FUN_00406e20(4);
        DAT_0069c994 = 0x4e;
        DAT_006e8b04 = 0xe;
        DAT_006b7428 = *(unsigned int *)(&DAT_006e574c + DAT_006b7580 * 0x40);
        DAT_0069c994 = DAT_006b7428;
        FUN_00416e90();
        break;
    default:
        iVar1 = DAT_006b7580;
        DAT_006b7580 = DAT_00715090;
        FUN_0042a4c0(iVar1, 1);
        FUN_0042a4c0(DAT_006b7580, 1);
        FUN_0042a680(1);
        break;
    }
}
