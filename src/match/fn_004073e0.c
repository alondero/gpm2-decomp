// MATCH: exact
// Oracle function at virtual address 0x004073e0. Workflow: docs/MATCHING.md

extern int DAT_00715088;
extern char DAT_006e5720[];
void FUN_00406630();

void FUN_004073e0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    FUN_00406630(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_006e5720[(DAT_00715088 - 1) * 64] = 9;
}
