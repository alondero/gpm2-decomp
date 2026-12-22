// MATCH: exact
// Oracle function at virtual address 0x004d7960.

extern char DAT_005beb90;
extern char DAT_005beb92;
extern int page_choice_2;
extern int page_choice_3;
extern short player_team;
extern int control_count;
extern char DAT_0071a848;
extern char DAT_0071a84c;
extern char DAT_0071a850;
extern char DAT_0071a854;
extern char DAT_0071a858;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int add_icon_bar(void);
int FUN_004d7af0(void);
int FUN_004d7b20(void);
int abs();

void FUN_004d7960(void)
{
    int iVar1;

    iVar1 = 0x1ae;
    open_page(FUN_004d7af0, FUN_004d7b20, ignore_key);
    add_control(1, &DAT_0071a848, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(2, &DAT_0071a84c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (page_choice_2 != 1) {
        add_control(3, &DAT_0071a850, 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(4, &DAT_0071a854, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        FUN_0044fe20(control_count - 1, 0);
        iVar1 = iVar1 - 0x8c;
    }
    if ((abs((int)*(short *)(&DAT_005beb90 + page_choice_3 * 0x2a + player_team * 0xb7c)) == 4) && (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + player_team * 0xb7c) == 0)) {
        add_control(5, &DAT_0071a858, 0x23a, 0x135, 0, 0x20, 0, 0xf, 0);
    }
    add_icon_bar();
    show_page(0);
}
