// MATCH: exact
// Oracle function at virtual address 0x00535fb0.

extern char DAT_0054ccb0[];
extern char short_team_names[];
int strcmp();

int team_of_machine(int machine)
{
    int i;

    for (i = 0; i < 0xd; i++) {
        if (strcmp((char *)&((short *)DAT_0054ccb0)[machine * 35] + 0x18, &short_team_names[i * 10]) == 0) {
            return i;
        }
    }
    return 0;
}
