// MATCH: exact
// Oracle function at virtual address 0x00464470.

extern unsigned char DAT_00680396;
int rand();

unsigned int FUN_00464470(void)
{
    int roll;

    roll = (rand() * 10) / 0x7fff;
    if ((roll < 4) || (DAT_00680396 == 1)) {
        DAT_00680396 = 1;
        return 0;
    }
    else {
        return 1;
    }
}
