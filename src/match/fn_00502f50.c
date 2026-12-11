// MATCH: exact
// Oracle function at virtual address 0x00502f50. Workflow: docs/MATCHING.md

int FUN_00502f90();
int FUN_00507f10();

void FUN_00502f50()
{
    int aa[6];

    aa[4] = 1;
    aa[0] = 2;
    FUN_00507f10(0xfc, 0, aa, FUN_00502f90);
}
