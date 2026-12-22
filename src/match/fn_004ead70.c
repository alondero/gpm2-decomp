// MATCH: exact
// Oracle function at virtual address 0x004ead70.

extern int DAT_0069c994;
extern unsigned char season_number;
extern int DAT_007153fc;
extern int active_control;
int FUN_00409dc0(char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_00450ad0(void);
int FUN_004e4e90(void);
int FUN_004e8400(void);

void FUN_004ead70(void)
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
        FUN_004e4e90();
        break;
    case 3:
        DAT_0069c994 = DAT_0069c994 + 0x10;
        if ((int)(season_number - 1) <= DAT_0069c994) {
            DAT_0069c994 = season_number - 1;
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(4, 0);
        FUN_0044ead0(0);
        break;
    case 4:
        DAT_0069c994 = DAT_0069c994 - 0x10;
        if (DAT_0069c994 <= 0) {
            FUN_0044fe20(4, 0);
            DAT_0069c994 = 0;
        }
        FUN_0044fe90(3, 0);
        FUN_0044ead0(0);
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
