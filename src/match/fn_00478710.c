// MATCH: exact
// Oracle function at virtual address 0x00478710.

extern unsigned char DAT_00717e98;
extern unsigned char DAT_00717e9c;
extern unsigned char DAT_00717ea0;
extern unsigned char DAT_00717ea4;
extern unsigned char DAT_00717ea8;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_research_project_page(void);
int research_project_page_action(void);

void show_research_project_page(void)
{
    int iVar2;
    int iVar1;
    int local_8;

    open_page(draw_research_project_page, research_project_page_action, ignore_key);
    add_control(0, &DAT_00717e98, 0x23a, 0x199, 2, 0x400d, 1, 0xb, 0);
    add_control(0, &DAT_00717e9c, 0x1ae, 0x199, 2, 0x4025, 1, 0xd, 0);
    add_control(0, &DAT_00717ea0, 500, 0x199, 2, 0x4027, 1, 0xf, 0);
    iVar2 = 0x82;
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1, iVar1 = iVar1 + 0x14) {
        iVar1 = local_8 * 0x14 + 0x82;
        add_control(0, &DAT_00717ea4, iVar2 + 0x82, iVar1 - 2, 0, 0, 0, 0, 8);
        add_control(0, &DAT_00717ea8, iVar2 + 0x6e, iVar1 - 2, 0, 0, 0, 0, 0x10);
        FUN_0044e980(0, iVar2 - 4, iVar1, 0x87, 0x10);
    }
    add_icon_bar();
    show_page(0);
}
