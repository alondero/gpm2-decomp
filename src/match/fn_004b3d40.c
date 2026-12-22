// MATCH: exact
// Oracle function at virtual address 0x004b3d40.

extern unsigned char DAT_0069f2a6;
int FUN_004b3530(int param_1);

void FUN_004b3d40(int param_1)
{
    switch((&DAT_0069f2a6)[param_1 * 0xe78]) {
    case 0:
        FUN_004b3530(0x20, 0);
        break;
    case 1:
        FUN_004b3530(0x21, 0);
        break;
    case 2:
        FUN_004b3530(0x12, 0);
        break;
    case 3:
        FUN_004b3530(0x15, 0);
        break;
    case 4:
        FUN_004b3530(0x17, 0);
        break;
    case 5:
        FUN_004b3530(0x19, 0);
        break;
    case 6:
        FUN_004b3530(0x1a, 0);
        break;
    case 7:
        FUN_004b3530(0x1b, 0);
        break;
    case 8:
        FUN_004b3530(0x1c, 0);
        break;
    case 9:
        FUN_004b3530(0x1d, 0);
        break;
    case 10:
        FUN_004b3530(0x1e, 0);
        break;
    default:
        FUN_004b3530(0x11, 0);
        break;
    }
}
