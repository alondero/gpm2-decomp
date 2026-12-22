// MATCH: exact
// Oracle function at virtual address 0x00477dc0.

extern unsigned int DAT_00589fdc;
extern unsigned short DAT_00645d02;
extern unsigned int active_control;
int FUN_00453c40(void);
int FUN_00457140(void);
int FUN_00458c60(void);
int FUN_0046a170(void);
int FUN_00477e50(void);

void FUN_00477dc0(void)
{
    DAT_00645d02 = 6;
    switch(active_control) {
    case 1:
        FUN_00453c40();
        break;
    case 2:
        FUN_00457140();
        break;
    case 3:
        FUN_00458c60();
        break;
    case 4:
        DAT_00589fdc = 0;
        FUN_0046a170();
        break;
    case 5:
        FUN_00477e50();
        break;
    }
}
