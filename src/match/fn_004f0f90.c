// MATCH: exact
// Oracle function at virtual address 0x004f0f90.

extern short DAT_00645d02;
extern int page_choice_1;
extern int page_choice_3;
extern short player_team;
extern char DAT_006e8b10;
extern char DAT_0071b2b4;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int FUN_004e06a0(int param_1);
int FUN_004f1110(void);
int FUN_004f17c0(void);
int rand();

void FUN_004f0f90(void)
{
    page_choice_1 = (int)player_team;
    if (DAT_00645d02 == 10) {
        open_page(FUN_004f1110, FUN_004f17c0, no_key_action);
    }
    else {
        open_page(FUN_004f1110, FUN_004f17c0, ignore_key);
    }
    add_control(0, &DAT_0071b2b4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_006e8b10, 0x1c, 0x57, 5, 0, 0, 0, 0);
    add_control(1, &DAT_006e8b10 + 36, 0x1c, 0x7f, 5, 0, 0, 0, 0);
    add_control(2, &DAT_006e8b10 + 72, 0x1c, 0xa7, 5, 0, 0, 0, 0);
    add_control(3, &DAT_006e8b10 + 108, 0x1c, 0xcf, 5, 0, 0, 0, 0);
    add_control(4, &DAT_006e8b10 + 144, 0x1c, 0xf7, 5, 0, 0, 0, 0);
    if (DAT_00645d02 == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    page_choice_3 = (rand() * 5) / 0x7fff;
    show_page(0);
    FUN_004e06a0(0x1f);
}
