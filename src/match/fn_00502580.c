// MATCH: exact
// Oracle function at virtual address 0x00502580. Workflow: docs/MATCHING.md

int FUN_00502670();
int FUN_00506b90();

void FUN_00502580()
{
    int aa[6];

    aa[4] = 1;
    FUN_00506b90(0xfe, 0, aa, FUN_00502670);
}
