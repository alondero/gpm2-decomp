// MATCH: exact
extern short DAT_0067d9d6;
void FUN_0052c5d0(int mask, int now);
void FUN_00482880(int mask, int now);

void FUN_00482840(int mask, int now)
{
    if (DAT_0067d9d6 != 0) {
        FUN_0052c5d0(mask, now);
    } else {
        FUN_00482880(mask, now);
    }
}
