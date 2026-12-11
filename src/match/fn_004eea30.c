// MATCH: exact
// Oracle function at virtual address 0x004eea30. Workflow: docs/MATCHING.md

extern int DAT_005b03e0;
void FUN_0044e090();

void FUN_004eea30()
{
    if (DAT_005b03e0 != 0) {
        FUN_0044e090(DAT_005b03e0);
    }
}
