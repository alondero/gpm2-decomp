// MATCH: exact
// Oracle function at virtual address 0x00507600. Workflow: docs/MATCHING.md


int FUN_00507600(int param_1)
{
    switch (param_1) {
    case 8:
    case 9:
    case 10:
        return 0;
    default:
        return 1;
    }
}
