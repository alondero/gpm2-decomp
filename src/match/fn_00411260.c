// MATCH: exact
// Oracle function at virtual address 0x00411260.

extern short DAT_0071615a[];

int set_winning_team_points(int season, int points)
{
    DAT_0071615a[season] = points;
    return points;
}
