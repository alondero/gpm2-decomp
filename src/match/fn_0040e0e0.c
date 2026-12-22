// MATCH: exact
// Oracle function at virtual address 0x0040e0e0.

extern unsigned short DAT_006b4754;
extern unsigned int panel_control;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_00406e20(unsigned char param_1);
int FUN_00472f60(int param_1, int param_2);
int FUN_00523390(void);
int FUN_005270a0(void);

void FUN_0040e0e0(void)
{
    switch (panel_control) {
    case 0:
        FUN_00406e20(0);
        FUN_00523390();
        FUN_005270a0();
        break;
    default:
        FUN_00472f60(panel_control, 2);
        FUN_00406830(panel_control, 0);
        if (((int)(unsigned int)DAT_006b4754 >> (panel_control + 3) & 1) != 0) {
            DAT_006b4754 = ~(1 << (panel_control + 3)) & DAT_006b4754;
        }
        else {
            DAT_006b4754 = (1 << (panel_control + 3)) | DAT_006b4754;
        }
        break;
    }
}
