// MATCH: exact
// Oracle function at virtual address 0x00410350.

extern char DAT_0069f4ec;
extern int DAT_006be744;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern char DAT_00715be4;
extern char s_Money__00715bdc[];
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00410350(void)
{
    FUN_00406de0(s_Money__00715bdc, 0x46, 0x7b, 0, 0xb);
    FUN_0044af20(DAT_006e8eec + 0x6f, DAT_006be744 + 0x7b, 0x46, 0x10, 0x400);
    FUN_004a61e0(&DAT_00715be4, *(unsigned int *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78),
        DAT_006e8eec + 0x6f, DAT_006be744 + 0x7b, 0);
}
