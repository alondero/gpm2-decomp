// MATCH: exact
// Oracle function at virtual address 0x004111c0.

extern short DAT_0069f3e0[];

int points_in_season(int team, int season)
{
    return *(short *)((char *)DAT_0069f3e0 + team * 3704 + season * 28);
}
