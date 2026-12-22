// MATCH: exact
// Oracle function at virtual address 0x00524f00.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern int mouse_x;
extern int mouse_y;
int FUN_00524aa0();
void FUN_00524cf0();
void FUN_00525030();

void FUN_00524f00(int param_1)
{
    int pp;
    int mm;

    pp = FUN_00524aa0(mouse_x, mouse_y);
    if (pp != -1) {
        if (param_1 == 0) {
            DAT_0054dfac = pp;
        } else {
            DAT_0054dfc8 = pp;
        }
        if (DAT_0054dfc8 < DAT_0054dfac) {
            mm = DAT_0054dfac;
            DAT_0054dfac = DAT_0054dfc8;
            DAT_0054dfc8 = mm;
        }
        FUN_00524cf0(1);
        FUN_00525030();
    }
}
