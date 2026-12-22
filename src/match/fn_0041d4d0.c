// MATCH: exact
// Oracle function at virtual address 0x0041d4d0.

extern unsigned char DAT_0069eee4;

int team_with_next_staff(int kind, unsigned int person)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((unsigned char)(&DAT_0069eee4)[(kind - 4) * 0x34 + team * 0xe78] == person) {
            return team;
        }
    }
    return 0xe;
}
