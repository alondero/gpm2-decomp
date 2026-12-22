// MATCH: exact
// Oracle function at virtual address 0x004fccf0.

int FUN_004a3cf0();
int free_race_cars();
int FUN_005270f0();

void FUN_004fccf0()
{
    FUN_004a3cf0();
    free_race_cars();
    FUN_005270f0();
}
