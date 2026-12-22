// MATCH: exact
// Oracle function at virtual address 0x00406770.

extern int (*DAT_006be6f0)();
extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned char ui_mode;
extern unsigned int panel_height;
extern unsigned int panel_width;
extern unsigned char DAT_00713d00;
extern int panel_control_count;
extern unsigned char panel_flags;
int FUN_00405830(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004079d0(unsigned int param_1);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00406770(int param_1)
{
    int local_8;

    local_8 = 0;
    ui_mode = 0xb;
    if (((panel_flags & 0x20) == 0x20) == 0) {
        FUN_00405830(panel_x, panel_y, panel_width >> 5, panel_height >> 5, &DAT_00713d00);
    }
    ui_mode = 10;
    (*DAT_006be6f0)();
    for (; local_8 + 0 < panel_control_count; local_8 = local_8 + 1) {
        FUN_00406830(local_8, 4);
    }
    FUN_004079d0(5);
    if ((param_1 & 4) == 0) {
        FUN_0044d670(0, 0, 0x280, 0x1cb);
    }
}
