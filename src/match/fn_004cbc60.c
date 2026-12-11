// MATCH: exact
// Oracle function at virtual address 0x004cbc60. Workflow: docs/MATCHING.md

struct rec44 { int x[11]; };
extern char DAT_005ca180[];
extern unsigned char DAT_005ca008;
extern int DAT_005ca098;

void FUN_004cbc60(int param_1)
{
    *(struct rec44 *)&DAT_005ca180[DAT_005ca008 * 44] = *(struct rec44 *)param_1;
    DAT_005ca098++;
    DAT_005ca008++;
}
