// MATCH: exact
// Oracle function at virtual address 0x00531520. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;
int FUN_00531720();
void FUN_00508fc0(int param_1,int param_2,int param_3,int param_4);

void FUN_00531520(int record)
{
    struct {
        int pp;
        int pos;
        unsigned char buffer[152];
        unsigned char *out;
    } s;

    s.out = s.buffer;
    *s.out = record;
    s.out++;
    for (s.pp = 0; s.pp < 3; s.pp++) {
        s.pos = ((record * 3 + s.pp) * 514) * 3 + DAT_00638ba8;
        s.out = (unsigned char *)FUN_00531720(s.pos,s.out);
    }
    FUN_00508fc0(0x3e,s.buffer,(int)s.out - (int)s.buffer,1);
}
