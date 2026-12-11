// MATCH: exact
extern int DAT_00717610;
extern short DAT_0067d9d6;
void FUN_00533b50();
void FUN_0052bcb0();
void FUN_00519760();

void FUN_00530520()
{
    if (DAT_00717610 == 1) {
        FUN_00533b50();
        if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        } else {
            FUN_00519760();
        }
    }
}
