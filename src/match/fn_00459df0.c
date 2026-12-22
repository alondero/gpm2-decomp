// MATCH: exact
// Oracle function at virtual address 0x00459df0.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
int FUN_004f9db0(int param_1);
int FUN_0050bbd0(unsigned int param_1, int param_2);

unsigned int FUN_00459df0(int param_1)
{
    if (DAT_00645d02 == 5) {
        DAT_0069c998 = FUN_0050bbd0(DAT_0069c994, param_1 + 1);
        if (param_1 == DAT_0069c998) {
            return 0;
        }
        else {
            return 1;
        }
    }
    else if (DAT_00645d02 == 7) {
        DAT_0069c998 = FUN_004f9db0(DAT_0069c998);
        return 1;
    }
    else {
        DAT_0069c998 = DAT_0069c998 + 1;
        if (DAT_0069c998 == 3) {
            DAT_0069c998 = 0;
        }
        return 1;
    }
}
