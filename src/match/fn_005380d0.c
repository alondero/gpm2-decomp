// MATCH: exact
// Oracle function at virtual address 0x005380d0.

extern int network_game;

int FUN_005380d0(int param_1)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int))(*(int *)network_game + 0x24))(network_game, param_1);
    }
    return result;
}
