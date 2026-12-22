// MATCH: exact
// Oracle function at virtual address 0x004c3a60.

extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char newest_legal_part;
extern char next_legal_part;
extern short minimum_weight;
extern short banned_driver_aids;
extern short next_banned_driver_aids;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern int DAT_0069cf08;
extern char races_in_season;
extern short race_index;
extern char season_number;
int add_event(unsigned char param_1, unsigned char param_2, unsigned char param_3);

void FUN_004c3a60(void)
{
    struct {
        int mask;
        int loop;
    } f;

    f.mask = 0;
    f.mask = ((unsigned int)(unsigned short)banned_driver_aids + 0) ^ (unsigned int)(unsigned short)next_banned_driver_aids;
    banned_driver_aids = next_banned_driver_aids;
    for (f.loop = 0; f.loop < 0x13; f.loop = f.loop + 1) {
        if ((*(char *)((int)&newest_legal_part + f.loop) + 0) != (&next_legal_part)[f.loop]) {
            f.mask = f.mask | 1 << (f.loop + 9);
        }
        *(unsigned char *)((int)&newest_legal_part + f.loop) = (&next_legal_part)[f.loop];
    }
    if (DAT_0069cf00 != DAT_0069ced0) {
        f.mask = f.mask | 0x20000000;
        DAT_0069ced2 = DAT_0069ced0;
        DAT_0069ced0 = DAT_0069cf00;
    }
    if ((minimum_weight + 0) != DAT_0069cf02) {
        f.mask = f.mask | 0x10000000;
        minimum_weight = DAT_0069cf02;
    }
    DAT_0069cf08 = f.mask;
    if ((DAT_0069cf08 != 0) &&
        (((unsigned int)(unsigned char)season_number != 9) || ((int)(unsigned char)races_in_season > race_index + 1))) {
        add_event(1, 0, 1, 1, f.mask, 0xffffffff);
    }
}
