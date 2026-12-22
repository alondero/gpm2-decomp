// MATCH: exact
// Oracle function at virtual address 0x005130a0.

extern unsigned char DAT_00638b80[];
extern short focus_car;
extern unsigned char DAT_00645db0[];
extern unsigned char DAT_00645e40[];
extern unsigned char DAT_0066e510[];
void show_race_message();

void FUN_005130a0()
{
    if (DAT_00638b80[0 + focus_car] == DAT_0066e510[focus_car]) {
    } else {
        show_race_message(1, DAT_00645e40[DAT_00645db0[focus_car] + focus_car * 10] + 0x3e8);
    }
}
