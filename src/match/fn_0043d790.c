// MATCH: exact
// Oracle function at virtual address 0x0043d790.

extern char DAT_00697438;
extern char DAT_0069c874;
extern short DAT_00716250;

void FUN_0043d790(void)
{
    switch ((int)DAT_00716250) {
    case 0:
        DAT_0069c874 = 0x24;
        DAT_00697438 = 0x24;
        break;
    case 1:
        DAT_0069c874 = 0x7b;
        DAT_00697438 = 0xa3;
        break;
    case 2:
        DAT_0069c874 = 0x7c;
        DAT_00697438 = 0xa5;
        break;
    }
}
