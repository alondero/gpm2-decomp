// MATCH: exact
// Oracle function at virtual address 0x0047fef0.

extern unsigned int DAT_0067dc3c;
extern unsigned int DAT_0069c998;
extern unsigned int active_control;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_00450ad0(void);
int FUN_0047bb50(void);
int FUN_0047e8e0(void);

void FUN_0047fef0(void)
{
    switch(active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        if (DAT_0067dc3c == 1) {
            FUN_0047e8e0();
        }
        else {
            FUN_0040b0a0();
        }
        break;
    case 4:
        FUN_0047bb50();
        break;
    case 2:
        DAT_0069c998 = DAT_0069c998 + 10;
        if (DAT_0069c998 + 10 >= 0x16) {
            FUN_0044fe20(active_control, 0);
        }
        FUN_0044fe90(3, 0);
        FUN_0044ead0(0);
        break;
    case 3:
        DAT_0069c998 = DAT_0069c998 - 10;
        if ((int)(DAT_0069c998 - 10) < 0) {
            FUN_0044fe20(active_control, 0);
        }
        FUN_0044fe90(2, 0);
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
