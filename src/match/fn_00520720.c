// MATCH: exact
// Oracle function at virtual address 0x00520720. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern int DAT_0069eb3b[];
int FUN_00514530();

void FUN_00520720()
{
    struct {
        int pp;
        int unused;
    } s;

    s.pp = 0;
    s.unused = 0;
    for (; s.pp < 0x27; s.pp++) {
        if (((unsigned char *)&DAT_0069eb3b[
            *(short *)(DAT_00638ba8 + s.pp * 0x606 + 0x24) * 926])[0] == 0 &&
            DAT_00638ba8[s.pp * 0x606 + 0x514] < 8) {
            DAT_00638ba8[s.pp * 0x606 + 0x7e] = FUN_00514530(s.pp);
        }
    }
}
