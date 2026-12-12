// MATCH: exact
// Oracle function at virtual address 0x00506b90. Workflow: docs/MATCHING.md

struct Fun00506b90Copy {
    int words[6];
};

extern int DAT_0055d530[];
extern int DAT_0055d548;
extern int DAT_0055d54c;
extern int DAT_0055d564[];
extern int DAT_0055d5b0;
int FUN_00506c40();

void FUN_00506b90(int a,int flags,int source,int mode)
{
    struct {
        int pp;
        int type;
    } s;

    DAT_0055d5b0 = mode;
    DAT_0055d548 = 0;
    DAT_0055d54c = 0;
    for (s.pp = 0; s.pp < 4; s.pp++) {
        DAT_0055d564[s.pp * 6] = 0;
    }
    *(struct Fun00506b90Copy *)DAT_0055d530 = *(struct Fun00506b90Copy *)source;
    if (mode == 0) {
        s.type = 7;
    } else {
        s.type = 3;
        flags |= 2;
    }
    FUN_00506c40(s.type,1,a,flags,DAT_0055d530,0x84);
}
