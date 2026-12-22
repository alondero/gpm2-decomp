// MATCH: exact
// Oracle function at virtual address 0x00502f50.

int FUN_00502f90();
int ask_other_players();

void FUN_00502f50()
{
    int aa[6];

    aa[4] = 1;
    aa[0] = 2;
    ask_other_players(0xfc, 0, aa, FUN_00502f90);
}
