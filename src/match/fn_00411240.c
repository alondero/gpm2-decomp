// MATCH: exact
// Oracle function at virtual address 0x00411240.

extern short DAT_0071615a[];

int winning_team_points(int place)
{
    return DAT_0071615a[place];
}
