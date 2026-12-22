// MATCH: exact
// Oracle function at virtual address 0x004c3a60.

extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069ced4;
extern char DAT_0069cee7;
extern short DAT_0069cefa;
extern short DAT_0069cefc;
extern short DAT_0069cefe;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern int DAT_0069cf08;
extern char races_in_season;
extern short race_index;
extern char season_number;
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);

void FUN_004c3a60(void)
{
    struct {
        int mask;
        int loop;
    } f;

    f.mask = 0;
    f.mask = ((unsigned int)(unsigned short)DAT_0069cefc + 0) ^ (unsigned int)(unsigned short)DAT_0069cefe;
    DAT_0069cefc = DAT_0069cefe;
    for (f.loop = 0; f.loop < 0x13; f.loop = f.loop + 1) {
        if ((*(char *)((int)&DAT_0069ced4 + f.loop) + 0) != (&DAT_0069cee7)[f.loop]) {
            f.mask = f.mask | 1 << (f.loop + 9);
        }
        *(unsigned char *)((int)&DAT_0069ced4 + f.loop) = (&DAT_0069cee7)[f.loop];
    }
    if (DAT_0069cf00 != DAT_0069ced0) {
        f.mask = f.mask | 0x20000000;
        DAT_0069ced2 = DAT_0069ced0;
        DAT_0069ced0 = DAT_0069cf00;
    }
    if ((DAT_0069cefa + 0) != DAT_0069cf02) {
        f.mask = f.mask | 0x10000000;
        DAT_0069cefa = DAT_0069cf02;
    }
    DAT_0069cf08 = f.mask;
    if ((DAT_0069cf08 != 0) &&
        (((unsigned int)(unsigned char)season_number != 9) || ((int)(unsigned char)races_in_season > race_index + 1))) {
        FUN_004c3c40(1, 0, 1, 1, f.mask, 0xffffffff);
    }
}
