// MATCH: exact
// Oracle function at virtual address 0x00411200.

extern char DAT_0069f3e0[];

int set_points_in_season(int team, int season, int points)
{
    *(short *)&DAT_0069f3e0[team * 3704 + season * 28] = points;
    return points;
}
