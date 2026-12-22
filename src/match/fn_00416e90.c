// MATCH: exact
// Oracle function at virtual address 0x00416e90.

extern int network_mode;
extern int DAT_0069c994;
extern char DAT_006e9328;
int FUN_00406e20();
int FUN_00416f20();
int show_area();
int FUN_00502670();
int FUN_00506b90();
int FUN_00509ed0();

void FUN_00416e90()
{
    int aa[6];

    DAT_006e9328 = 8;
    if (network_mode != 0) {
        FUN_00406e20(4);
        show_area(0, 0, 0x280, 0x1cc);
        FUN_00509ed0();
        aa[4] = 0x47;
        aa[0] = DAT_006e9328;
        aa[2] = DAT_0069c994;
        FUN_00506b90(0xfe, 0, aa, FUN_00502670);
    } else {
        FUN_00416f20();
    }
}
