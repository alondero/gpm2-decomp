// MATCH: exact
// Oracle function at virtual address 0x00453970.

extern int DAT_00589fdc;
extern int DAT_0069c994;
extern short DAT_006dc7e0;
int FUN_00453c40(void);
int FUN_00457140(void);
int FUN_00458c60(void);
int FUN_004601a0(void);
int FUN_004618a0(void);
int FUN_004695a0(void);
int FUN_0046a170(void);

void FUN_00453970(unsigned int param_1)
{
    DAT_0069c994 = (int)DAT_006dc7e0;
    switch(param_1) {
    case 0:
        FUN_00453c40();
        break;
    case 1:
        FUN_00457140();
        break;
    case 2:
        FUN_00458c60();
        break;
    case 3:
        DAT_00589fdc = 0;
        FUN_0046a170();
        break;
    case 4:
        FUN_004695a0();
        break;
    case 5:
        FUN_004601a0();
        break;
    case 6:
        FUN_004618a0();
        break;
    }
}
