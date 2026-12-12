// MATCH: exact
// Oracle function at virtual address 0x00520980. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;
extern int DAT_0069eb3b[];
int FUN_00514530();

void FUN_00520980(int param_1)
{
    if (*(unsigned char *)&DAT_0069eb3b[*(short *)(DAT_00638ba8 + param_1 * 1542 + 0x24) * 926] == 0) {
        *(unsigned char *)(DAT_00638ba8 + param_1 * 1542 + 0x7e) = FUN_00514530(param_1);
    }
}
