// MATCH: exact
// Oracle function at virtual address 0x00407420. Workflow: docs/MATCHING.md

extern int DAT_00715088;
extern int DAT_0071508c;
extern char DAT_006e5720[];
void FUN_00406630();

void FUN_00407420(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    FUN_00406630(param_1, param_2, param_3, param_4, param_5);
    *(int *)&DAT_006e5720[(DAT_00715088 - 1) * 64] = 0xa;
    DAT_0071508c |= 0x10;
}
