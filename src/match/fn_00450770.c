// MATCH: exact
// Oracle function at virtual address 0x00450770.

extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00450620(void);

void FUN_00450770(void)
{
    switch ((int)DAT_006e8ef0) {
    case 11:
        if (DAT_00717610 != 9999) {
            FUN_0044eb90(DAT_00717610, 0);
        }
        DAT_00717610 = 9999;
        FUN_00450620();
        break;
    case 10:
        if (DAT_00715090 != 9999) {
            FUN_00406830(DAT_00715090, 0);
        }
        DAT_00715090 = 9999;
        FUN_00450620();
        break;
    }
}
