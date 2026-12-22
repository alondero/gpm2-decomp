// MATCH: exact
// Oracle function at virtual address 0x0052bc30.

extern short DAT_0067d9d0[];
extern short two_cars_view_on;
extern short DAT_0067d9d8;
extern short DAT_0067d9da[];
extern short DAT_0067da2c;

void FUN_0052bc30()
{
    int i;

    for (i = 0; i < 3; i++) {
        DAT_0067d9d0[i] = -1;
    }
    for (i = 0; i < 0x27; i++) {
    }
    DAT_0067d9da[i] = -1;
    two_cars_view_on = 0;
    DAT_0067d9d8 = 0;
    DAT_0067da2c = 0;
}
