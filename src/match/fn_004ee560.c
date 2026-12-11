// MATCH: exact
// Oracle function at virtual address 0x004ee560. Workflow: docs/MATCHING.md

extern char *DAT_005b03d8;

void FUN_004ee560(int param_1, int param_2, char param_3)
{
    DAT_005b03d8[param_2 * 320 + param_1] = param_3;
}
