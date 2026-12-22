// MATCH: exact
// Oracle function at virtual address 0x00464e40.

unsigned int FUN_00464eb0(int team, int seat);

unsigned int FUN_00464e40(unsigned int team)
{
    if ((FUN_00464eb0(team, 0)) && (FUN_00464eb0(team, 1)) && (FUN_00464eb0(team, 2))) {
        return 1;
    }
    else {
        return 0;
    }
}
