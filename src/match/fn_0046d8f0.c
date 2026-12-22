// MATCH: exact
// Oracle function at virtual address 0x0046d8f0.

extern unsigned char session_type;
extern unsigned int DAT_00695f00;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int panel_control;
extern unsigned char DAT_007176e0;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_00406e20(unsigned char param_1);
int FUN_00457870(void);
int FUN_0046dd90(int param_1, int param_2, int param_3, int param_4);
int FUN_0046e0b0(int param_1, unsigned int param_2, int param_3, int param_4);
int FUN_0046e4c0(int param_1, unsigned int param_2, int param_3, int param_4);
int FUN_0046e920(int param_1, unsigned int param_2, int param_3, int param_4);
int FUN_00473090(int param_1, int param_2, int param_3, int param_4);

void FUN_0046d8f0(void)
{
    unsigned int local_c;
    unsigned int local_8;

    if (DAT_007176e0 != 0) {
        local_c = 0;
        local_8 = 0x13;
    }
    else {
        if (DAT_00695f00 == FUN_00457870) {
            local_c = 0xb;
            local_8 = 0x13;
        }
        else {
            local_c = 0;
            local_8 = 0xb;
        }
    }
    switch(panel_control) {
    case 0:
        FUN_00406e20(0);
        break;
    case 1:
        FUN_0046dd90(DAT_0069c994, DAT_0069c998, local_c, local_8);
        break;
    case 2:
        FUN_0046e4c0(DAT_0069c994, DAT_0069c998, local_c, local_8);
        break;
    case 3:
        FUN_0046e920(DAT_0069c994, DAT_0069c998, local_c, local_8);
        break;
    case 4:
        FUN_0046e0b0(DAT_0069c994, DAT_0069c998, local_c, local_8);
        break;
    case 5:
        DAT_007176e0 = 1 - DAT_007176e0;
        if (session_type != 0) {
            FUN_00473090(panel_control, panel_control, DAT_007176e0, 1);
        }
        else {
            FUN_00473090(panel_control, panel_control, DAT_007176e0, 0);
        }
        FUN_00406830(panel_control, 0);
        break;
    }
}
