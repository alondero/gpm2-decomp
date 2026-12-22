// MATCH: exact
// Oracle function at virtual address 0x00453250.

extern int DAT_0068040c;
extern int DAT_0069c99c;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_004523e0(int param_1, unsigned int param_2);
int FUN_00452f10(unsigned int param_1, int param_2);
int FUN_00453320(void);
int FUN_004534a0(void);

void FUN_00453250(void)
{
    int iVar1;

    switch (DAT_00715090) {
    case 1:
        FUN_00406e20(4);
        DAT_0069c99c = FUN_004523e0((int)DAT_006dc7e0, DAT_006e8b04);
        if (DAT_0069c99c < 0) {
            FUN_004534a0();
        }
        else {
            FUN_00453320();
        }
        break;
    case 0:
        FUN_00406e20(0);
        DAT_006e8b04 = DAT_0068040c;
        break;
    default:
        iVar1 = DAT_006e8b04;
        DAT_006e8b04 = DAT_00715090 - 2;
        FUN_00452f10(iVar1, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
