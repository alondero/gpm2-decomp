// MATCH: exact
// Oracle function at virtual address 0x005385d0.

extern int network_game;

int write_direct_play_player_data(int param_1, int param_2, int param_3, int param_4)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int, int, int, int))(*(int *)network_game + 0x74))(network_game, param_1, param_2, param_3, param_4);
    }
    return result;
}
