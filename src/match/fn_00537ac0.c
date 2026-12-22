// MATCH: exact
// Oracle function at virtual address 0x00537ac0.

extern int network_player;
int __stdcall DdeGetData(int, int *, int, int);

int FUN_00537ac0(int param_1)
{
    int pp;

    return 0;
    if (network_player != 0) {
        return 0;
    }
    if (param_1 == 0) {
        return 0;
    }
    if (DdeGetData(param_1, &pp, 1, 0) != 0) {
        return 1;
    }
    return 0;
}
