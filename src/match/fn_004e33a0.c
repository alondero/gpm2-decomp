// MATCH: exact
// Oracle function at virtual address 0x004e33a0.

extern unsigned int DAT_0069c998;
extern unsigned int active_control;
extern unsigned char DAT_0071aa98;
extern unsigned char DAT_0071aa9c;
int FUN_00409dc0(char param_1);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_004dee50(void);

void FUN_004e33a0(void)
{
    switch (active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_004dee50();
        break;
    case 2:
        DAT_0069c998 = 1 - DAT_0069c998;
        if (DAT_0069c998 != 0) {
            FUN_00450380(2, &DAT_0071aa98, 0, 0, 0xb, 0, 0);
        }
        else {
            FUN_00450380(2, &DAT_0071aa9c, 0, 0, 9, 0, 0);
        }
        FUN_0044ead0(0);
        break;
    }
}
