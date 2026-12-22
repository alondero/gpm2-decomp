// MATCH: exact
// Oracle function at virtual address 0x004fbbf0.

extern unsigned int DAT_0058a5f8;
extern unsigned int DAT_0058a5fc;
extern unsigned int DAT_0058a600;
extern unsigned int active_control;
int FUN_004a1f20(int param_1, int param_2);
int FUN_004f9db0(int param_1);
int FUN_004f9f40(void);
int FUN_004fbcb0(void);
int FUN_004fccf0(void);

void FUN_004fbbf0(void)
{
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (DAT_0058a5fc == 0) {
            DAT_0058a5fc = 2;
        }
        else {
            DAT_0058a5fc = DAT_0058a5fc - 1;
        }
        DAT_0058a5fc = FUN_004f9db0(DAT_0058a5fc);
        if (DAT_0058a5fc == -1) {
            FUN_004fbcb0();
            FUN_004fccf0();
        }
        else {
            DAT_0058a5f8 = FUN_004a1f20(DAT_0058a5fc, DAT_0058a600);
            FUN_004f9f40();
        }
        break;
    default:
        ;
    }
}
