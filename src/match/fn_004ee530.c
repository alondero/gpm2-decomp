// MATCH: exact
// Oracle function at virtual address 0x004ee530. Workflow: docs/MATCHING.md

extern int DAT_005b03e8;
extern int DAT_005b08d8;
int fclose();

void FUN_004ee530()
{
    if (DAT_005b03e8 != 0) {
        fclose(DAT_005b03e8);
        DAT_005b08d8 = 0;
    }
}
