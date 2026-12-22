// MATCH: exact
// Oracle function at virtual address 0x004cf780.

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca184;
extern int page_choice_1;
extern short player_team;
extern int DAT_006e8b04;
extern unsigned char DAT_006e9328;
int close_panel(unsigned char param_1);
int FUN_00413200(void);
int FUN_0041ea80(void);

void FUN_004cf780(void)
{
    close_panel(4);
    switch((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c]) {
    case 0xd:
        DAT_006e9328 = 4;
        DAT_006e8b04 = *(int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c);
        page_choice_1 = DAT_006e8b04;
        FUN_0041ea80();
        break;
    case 0xe:
        DAT_006e9328 = 5;
        DAT_006e8b04 = *(int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c);
        page_choice_1 = DAT_006e8b04;
        FUN_0041ea80();
        break;
    case 0xf:
        DAT_006e9328 = 6;
        DAT_006e8b04 = *(int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c);
        page_choice_1 = DAT_006e8b04;
        FUN_0041ea80();
        break;
    case 0x10:
        DAT_006e9328 = 7;
        DAT_006e8b04 = *(int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c);
        page_choice_1 = DAT_006e8b04;
        FUN_0041ea80();
        break;
    case 0x11:
        DAT_006e8b04 = (int)player_team;
        FUN_00413200();
        break;
    }
}
