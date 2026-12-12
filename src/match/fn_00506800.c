// MATCH: exact
// Oracle function at virtual address 0x00506800. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6[];
extern int DAT_0057b2ea[];

#pragma pack(push,1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record DAT_00589f00[];

int FUN_00506800(int param_1)
{
    int pp;

    if (DAT_0057b2ea[0] <= param_1) {
        return -1;
    }
    for (pp = param_1; DAT_0057b2ea[0] > pp; pp++) {
        DAT_00589f00[pp] = DAT_00589f00[pp + 1];
        if (pp + 1 == DAT_0057b2e6[0] + 0) {
            DAT_0057b2e6[0]--;
        }
    }
    if (param_1 == 0) {
        DAT_00589f00[0].data[0] = 1;
    }
}
