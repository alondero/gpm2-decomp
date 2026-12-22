// MATCH: exact
// Oracle function at virtual address 0x00411200.

extern char DAT_0069f3e0[];

int FUN_00411200(int team, int season, int points)
{
    *(short *)&DAT_0069f3e0[team * 3704 + season * 28] = points;
    return points;
}
