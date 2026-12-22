// MATCH: exact
// Oracle function at virtual address 0x004810e0.

extern int DAT_0061b258;
extern unsigned char DAT_00718784;
extern int FUN_004b3530();
extern int FUN_004f5890();

void FUN_004810e0(void)
{
    DAT_0061b258 = 1;
    if (FUN_004f5890(1) == 0) {
        switch (DAT_00718784) {
        case 0:
            FUN_004b3530(0x27, 0);
            break;
        case 1:
            FUN_004b3530(0x28, 0);
            break;
        case 2:
            FUN_004b3530(0x29, 0);
            break;
        default:
            FUN_004b3530(0x2a, 0);
            break;
        }
    }
    else {
        switch (DAT_00718784) {
        case 0:
            FUN_004b3530(0x2b, 0);
            break;
        case 1:
            FUN_004b3530(0x2c, 0);
            break;
        case 2:
            FUN_004b3530(0x2d, 0);
            break;
        default:
            FUN_004b3530(0x2e, 0);
            break;
        }
    }
    DAT_00718784++;
    if (DAT_00718784 >= 4) {
        DAT_00718784 = 0;
    }
}
