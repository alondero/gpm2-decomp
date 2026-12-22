// MATCH: exact
// Oracle function at virtual address 0x004df680.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern short race_index;
extern unsigned char season_number;
extern int active_control;
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_004c3df0(void);
int FUN_004d71a0(void);
int FUN_004e2cc0(void);
int FUN_004e8400(void);

void FUN_004df680(void)
{
    unsigned int local_8;

    local_8 = season_number - 1;
    if ((race_index == 0) && (DAT_00645d02 == 10)) {
        local_8 = local_8 + 1;
    }
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else if (DAT_00645d02 == 0) {
            FUN_004d71a0();
        }
        else {
            FUN_004e8400();
        }
        break;
    case 2:
        FUN_004e2cc0();
        break;
    case 3:
        DAT_0069c994 = DAT_0069c994 + 1;
        if ((int)local_8 <= DAT_0069c994 + 0) {
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(4, 0);
        FUN_0044ead0(0);
        break;
    case 4:
        DAT_0069c994 = DAT_0069c994 - 1;
        if (DAT_0069c994 == 0) {
            FUN_0044fe20(4, 0);
        }
        FUN_0044fe90(3, 0);
        FUN_0044ead0(0);
        break;
    }
}
