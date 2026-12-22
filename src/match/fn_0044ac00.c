// MATCH: exact
// Oracle function at virtual address 0x0044ac00.

extern int DAT_00697444;
extern int DAT_006be6f0;
extern char ui_mode;
int FUN_00406e20(unsigned char param_1);
int FUN_0044a4c0(void);
int FUN_0044ac50(int param_1, unsigned char param_2);

void FUN_0044ac00(void)
{
    if ((ui_mode == '\n') && (DAT_006be6f0 == FUN_0044a4c0)) {
        FUN_00406e20(0);
        FUN_0044ac50(DAT_00697444, 2);
    }
}
