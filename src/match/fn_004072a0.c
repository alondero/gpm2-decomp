// MATCH: exact
// Oracle function at virtual address 0x004072a0.

extern int DAT_006be6f4;
extern int DAT_00715078;
extern int DAT_00715090;
int FUN_00406830();

void FUN_004072a0(void)
{
    if (DAT_00715078 != 0) {
        if (DAT_00715090 != 0x270f) {
            FUN_00406830(DAT_00715090, 0);
            ((void (*)(void))DAT_006be6f4)();
            DAT_00715090 = 0x270f;
        }
    }
    DAT_00715078 = 0;
}
