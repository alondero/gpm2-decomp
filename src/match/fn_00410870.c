// MATCH: exact
// Oracle function at virtual address 0x00410870.

extern short player_team;
int achievement_level();
int sprintf();

void office_picture_name(int text)
{
    int pp;

    pp = 0;
    pp = achievement_level(player_team);
    sprintf(text, "phot%c.pcx", pp + 0x61);
}
