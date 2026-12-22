// MATCH: exact
// Oracle function at virtual address 0x004f3660.

extern unsigned int DAT_005b0220;
int FUN_004f0ca0(int param_1);
int FUN_004f1a20(int param_1);
int FUN_004f1e20(int param_1);
int FUN_004f2c30(int param_1);

void FUN_004f3660(unsigned int param_1)
{
    switch(DAT_005b0220) {
    case 1:
        FUN_004f0ca0(param_1);
        break;
    case 2:
        FUN_004f1a20(param_1);
        break;
    case 3:
        FUN_004f1e20(param_1);
        break;
    case 4:
        FUN_004f2c30(param_1);
        break;
    }
}
