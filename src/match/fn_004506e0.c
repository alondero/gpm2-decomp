// MATCH: exact
// Oracle function at virtual address 0x004506e0.

extern int DAT_00695f04;
extern int DAT_006be6f4;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_0071755c;
extern int DAT_00717610;
int FUN_004074b0();
int FUN_0044fce0();
int FUN_00450770();

void FUN_004506e0(void)
{
    if (DAT_0071755c == 1) {
        FUN_00450770();
    }
    else {
        switch ((int)DAT_006e8ef0) {
        case 11:
            if (FUN_0044fce0() == DAT_00717610) {
                ((void (*)(void))DAT_00695f04)();
            }
            break;
        case 10:
            if (FUN_004074b0() == DAT_00715090) {
                ((void (*)(void))DAT_006be6f4)();
            }
            break;
        }
    }
}
