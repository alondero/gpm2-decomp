// MATCH: exact
// Oracle function at virtual address 0x0041d4d0.

extern unsigned char DAT_0069eee4;

int FUN_0041d4d0(int param_1, unsigned int param_2)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((unsigned char)(&DAT_0069eee4)[(param_1 - 4) * 0x34 + team * 0xe78] == param_2) {
            return team;
        }
    }
    return 0xe;
}
