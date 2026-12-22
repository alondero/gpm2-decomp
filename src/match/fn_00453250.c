// MATCH: exact
// Oracle function at virtual address 0x00453250.

extern int DAT_0068040c;
extern int page_choice_3;
extern short player_team;
extern int DAT_006e8b04;
extern int panel_control;
int close_panel(unsigned char param_1);
unsigned int FUN_004523e0(int param_1, unsigned int param_2);
int FUN_00452f10(unsigned int param_1, int param_2);
int FUN_00453320(void);
int FUN_004534a0(void);

void FUN_00453250(void)
{
    int iVar1;

    switch (panel_control) {
    case 1:
        close_panel(4);
        page_choice_3 = FUN_004523e0((int)player_team, DAT_006e8b04);
        if (page_choice_3 < 0) {
            FUN_004534a0();
        }
        else {
            FUN_00453320();
        }
        break;
    case 0:
        close_panel(0);
        DAT_006e8b04 = DAT_0068040c;
        break;
    default:
        iVar1 = DAT_006e8b04;
        DAT_006e8b04 = panel_control - 2;
        FUN_00452f10(iVar1, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
