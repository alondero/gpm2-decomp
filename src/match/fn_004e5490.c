// MATCH: exact
// Oracle function at virtual address 0x004e5490. Workflow: docs/MATCHING.md

extern int DAT_005be7c0;
int FUN_00403340();
void FUN_004e54c0();

void FUN_004e5490()
{
    if (FUN_00403340("records.dat", &DAT_005be7c0, 0x3c2) == 0) {
        FUN_004e54c0();
    }
}
