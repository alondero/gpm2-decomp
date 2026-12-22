// MATCH: exact
// Oracle function at virtual address 0x00538440.

extern int network_game;

int receive_direct_play(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int, int, int, int, int))(*(int *)network_game + 0x64))(network_game, param_1, param_2, param_3, param_4, param_5);
    }
    return result;
}
