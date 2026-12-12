// MATCH: exact
// Oracle function at virtual address 0x00506790. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;

#pragma pack(push,1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record DAT_00589f00[];

int FUN_00506790(struct player_record *param_1)
{
    int pp;

    pp = 0;
    if (DAT_0057b2ea >= 4) {
        return -1;
    }
    DAT_0057b2e6 = DAT_0057b2ea;
    DAT_0057b2e6 = *(short *)((char *)param_1 + 2);
    DAT_00589f00[DAT_0057b2e6] = *param_1;
    return DAT_0057b2e6;
}
