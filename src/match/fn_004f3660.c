// MATCH: exact
// Oracle function at virtual address 0x004f3660.

extern unsigned int DAT_005b0220;
int FUN_004f0ca0(int redraw);
int FUN_004f1a20(int redraw);
int FUN_004f1e20(int redraw);
int FUN_004f2c30(int redraw);

void FUN_004f3660(unsigned int redraw)
{
    switch(DAT_005b0220) {
    case 1:
        FUN_004f0ca0(redraw);
        break;
    case 2:
        FUN_004f1a20(redraw);
        break;
    case 3:
        FUN_004f1e20(redraw);
        break;
    case 4:
        FUN_004f2c30(redraw);
        break;
    }
}
