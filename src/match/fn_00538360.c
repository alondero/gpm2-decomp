// MATCH: exact
// Oracle function at virtual address 0x00538360.

extern int network_game;

int FUN_00538360()
{
    return network_game != 0 ? 1 : 0;
}
