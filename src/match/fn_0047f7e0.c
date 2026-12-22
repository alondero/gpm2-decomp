// MATCH: exact
// Oracle function at virtual address 0x0047f7e0.

extern int DAT_0069c998;
extern short player_team;
extern int control_count;
extern char DAT_00718728;
extern char DAT_0071872c;
extern char DAT_00718730;
extern char DAT_00718734;
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004508b0(void);
int FUN_0047df70(int param_1);
int FUN_0047e000(int param_1);
int FUN_0047f9b0(void);
int FUN_0047fef0(void);

void FUN_0047f7e0(void)
{
    struct {
        int row;
        int keys[18];
    } frame;

    frame.keys[0] = 0x31;
    frame.keys[1] = 0x71;
    frame.keys[2] = 0x32;
    frame.keys[3] = 0x77;
    frame.keys[4] = 0x33;
    frame.keys[5] = 0x65;
    frame.keys[6] = 0x34;
    frame.keys[7] = 0x72;
    frame.keys[8] = 0x35;
    frame.keys[9] = 0x74;
    frame.keys[10] = 0x36;
    frame.keys[0xb] = 0x79;
    frame.keys[0xc] = 0x37;
    frame.keys[0xd] = 0x75;
    frame.keys[0xe] = 0x38;
    frame.keys[0xf] = 0x69;
    frame.keys[0x10] = 0x39;
    frame.keys[0x11] = 0x6f;
    frame.row = 0;
    DAT_0069c998 = 0;
    FUN_0044e0e0(FUN_0047f9b0, FUN_0047fef0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00718728, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044e240(0, &DAT_0071872c, 500, 0x199, 2, 0x4027, 1, 0xd, 0);
    if (DAT_0069c998 + 10 >= 0x16U) {
        FUN_0044fe20(control_count - 1, 0);
    }
    FUN_0044e240(0, &DAT_00718730, 0x1ae, 0x199, 2, 0x4025, 1, 0xf, 0);
    if (DAT_0069c998 - 10 < 0) {
        FUN_0044fe20(control_count - 1, 0);
    }
    if ((FUN_0047df70((int)player_team) != 0) || (FUN_0047e000((int)player_team) != 0)) {
        FUN_0044e240(0, &DAT_00718734, 0x23a, 0x167, 2, 0x67, 1, 3, 0);
    }
    FUN_004508b0();
    FUN_0044ead0(0);
}
