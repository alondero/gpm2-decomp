// MATCH: exact
// Oracle function at virtual address 0x005384a0.

extern int DAT_005487d8;
extern int network_game;
void free();

int FUN_005384a0()
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        if (DAT_005487d8 != 0) {
            free(DAT_005487d8);
            DAT_005487d8 = 0;
        }
        result = (*(int (__stdcall **)(int))(*(int *)network_game + 8))(network_game);
        network_game = 0;
    }
    return result;
}
