// MATCH: exact
// Oracle function at virtual address 0x00514f50. Workflow: docs/MATCHING.md

int FUN_00514f50(int param_1)
{
    int aa[12];

    aa[0] = 5;
    aa[1] = 0;
    aa[2] = 1;
    aa[3] = 2;
    aa[4] = 3;
    aa[5] = 4;
    aa[6] = 5;
    aa[7] = 0;
    aa[8] = 1;
    aa[9] = 2;
    aa[10] = 3;
    aa[11] = 4;
    return aa[param_1] + 0x1dc4;
}
