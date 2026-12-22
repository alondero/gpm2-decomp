// MATCH: exact
// Oracle function at virtual address 0x00537f10.

extern int network_game;

int FUN_00537f10()
{
    int pp;

    pp = 0x80004005;
    if (network_game != 0) {
        pp = (*(int (__stdcall **)(int))(*(int *)network_game + 0x10))(network_game);
    }
    return pp;
}
