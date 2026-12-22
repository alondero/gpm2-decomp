// MATCH: exact
// Oracle function at virtual address 0x00537fc0.

extern int network_game;
int memset();

int FUN_00537fc0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int pp;
    int aa[4];

    pp = 0x80004005;
    memset(aa, 0, 0x10);
    aa[0] = 0x10;
    aa[2] = param_2;
    if (network_game != 0) {
        pp = (*(int (__stdcall **)(int, int, int *, int, int, int, int))(*(int *)network_game + 0x18))(network_game, param_1, aa, param_3, param_4, param_5, 0);
    }
    return pp;
}
