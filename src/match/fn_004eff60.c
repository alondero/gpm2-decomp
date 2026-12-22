// MATCH: exact
// Oracle function at virtual address 0x004eff60.

extern short DAT_00645d02;
extern int page_choice_1;
extern char DAT_006bec10;
extern char DAT_006bec2e;
extern short player_team;
extern char DAT_0071b2a4;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int FUN_004e06a0(int param_1);
int FUN_004f00f0(void);
int FUN_004f0ae0(void);
unsigned int FUN_00511610(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004eff60(void)
{
    int local_2c;
    unsigned char abStack_24 [30];
    int local_8;

    for (local_2c = 0; local_2c < 5; local_2c = local_2c + 1) {
        abStack_24[local_2c * 6 + 4] = (unsigned char)local_2c;
        *(int *)(abStack_24 + local_2c * 6) = 10 - *(short *)(&DAT_006bec2e + local_2c * 0x24);
    }
    qsort(abStack_24, 5, 6, FUN_00511610);
    page_choice_1 = (int)player_team;
    if (DAT_00645d02 == 10) {
        open_page(FUN_004f00f0, FUN_004f0ae0, no_key_action);
    }
    else {
        open_page(FUN_004f00f0, FUN_004f0ae0, ignore_key);
    }
    add_control(0, &DAT_0071b2a4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    local_8 = 0x56;
    for (local_2c = 0; local_2c < 5; local_2c = local_2c + 1) {
        add_control(abStack_24[local_2c * 6 + 4], &DAT_006bec10 + (unsigned int)abStack_24[local_2c * 6 + 4] * 0x24, 0x1b
            , local_8, 5, 0, 0, 0, 0);
        local_8 = local_8 + 0x26;
    }
    if (DAT_00645d02 == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    FUN_004e06a0(0x19);
}
