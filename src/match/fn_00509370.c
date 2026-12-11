// MATCH: exact
// Oracle function at virtual address 0x00509370. Workflow: docs/MATCHING.md

extern char *DAT_0055dba8;
extern unsigned char DAT_0057b2fe;

void FUN_00509370(char param_1)
{
    *DAT_0055dba8 = param_1;
    DAT_0055dba8++;
    DAT_0057b2fe++;
}
