// MATCH: exact
// Oracle function at virtual address 0x00453970.

extern int DAT_00589fdc;
extern int page_choice_1;
extern short player_team;
int FUN_00453c40(void);
int FUN_00457140(void);
int FUN_00458c60(void);
int FUN_004601a0(void);
int FUN_004618a0(void);
int FUN_004695a0(void);
int FUN_0046a170(void);

void FUN_00453970(unsigned int param_1)
{
    page_choice_1 = (int)player_team;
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
