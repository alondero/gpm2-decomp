// MATCH: exact
// Oracle function at virtual address 0x0044fa20.

extern int DAT_00695f04;
extern int DAT_00715078;
extern int DAT_00717610;
int FUN_0044eb90();

void FUN_0044fa20(void)
{
    if (DAT_00715078 != 0) {
        if (DAT_00717610 != 0x270f) {
            FUN_0044eb90(DAT_00717610, 0);
            ((void (*)(void))DAT_00695f04)();
            DAT_00717610 = 0x270f;
        }
    }
    DAT_00715078 = 0;
}
