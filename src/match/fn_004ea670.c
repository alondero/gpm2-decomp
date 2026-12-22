// MATCH: exact
// Oracle function at virtual address 0x004ea670.

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_007153fc;
extern unsigned int active_control;
extern unsigned char DAT_0071b0e4;
extern unsigned char DAT_0071b0e8;
int FUN_00409dc0(char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_00450ad0(void);
int FUN_004e8400(void);

void FUN_004ea670(void)
{
    switch(active_control) {
    case 0:
        if (DAT_007153fc != 0) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        FUN_004e8400();
        break;
    case 2:
        DAT_0069c994 = 1 - DAT_0069c994;
        if (DAT_0069c994 != 0) {
            FUN_00450380(2, &DAT_0071b0e4, 0x70, 0, 0xf, 0, 0);
        }
        else {
            FUN_00450380(2, &DAT_0071b0e8, 0x70, 0, 0xd, 0, 0);
        }
        FUN_0044ead0(0);
        break;
    case 3:
        DAT_0069c998 = 0x10;
        FUN_0044fe90(4, 0);
        FUN_0044fe20(3, 0);
        FUN_0044ead0(0);
        break;
    case 4:
        DAT_0069c998 = 0;
        FUN_0044fe90(3, 0);
        FUN_0044fe20(4, 0);
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
