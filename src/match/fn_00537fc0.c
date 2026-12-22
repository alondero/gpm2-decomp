// MATCH: exact
// Oracle function at virtual address 0x00537fc0.

extern int network_game;
int memset();

int create_direct_play_player(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int result_2;
    int buffer[4];

    result_2 = 0x80004005;
    memset(buffer, 0, 0x10);
    buffer[0] = 0x10;
    buffer[2] = param_2;
    if (network_game != 0) {
        result_2 = (*(int (__stdcall **)(int, int, int *, int, int, int, int))(*(int *)network_game + 0x18))(network_game, param_1, buffer, param_3, param_4, param_5, 0);
    }
    return result_2;
}
