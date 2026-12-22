// MATCH: exact
// Oracle function at virtual address 0x004112b0.

extern short DAT_007161fa[];

int set_winning_driver_points(int season, int season_points)
{
    DAT_007161fa[season] = season_points;
    return season_points;
}
