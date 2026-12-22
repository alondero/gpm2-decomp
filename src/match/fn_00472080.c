// MATCH: exact
// Oracle function at virtual address 0x00472080.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int active_control;
extern char DAT_00717d58;
extern char DAT_00717d5c;
int FUN_00409dc0(char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_00450ad0(void);
int FUN_004707d0(void);
int FUN_004c3df0(void);

void FUN_00472080(void)
{
    switch (active_control) {
    case 0:
        if (DAT_00645d02 != 10) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004707d0();
        }
        break;
    case 2:
        DAT_0069c994 = 1 - DAT_0069c994;
        if (DAT_0069c994 != 0) {
            FUN_00450380(2, &DAT_00717d58, 0x6f, 0, 3, 0, 0);
        }
        else {
            FUN_00450380(2, &DAT_00717d5c, 0x6f, 0, 5, 0, 0);
        }
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
