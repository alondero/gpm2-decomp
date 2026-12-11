// MATCH: exact
// Oracle function at virtual address 0x00520450. Workflow: docs/MATCHING.md

int strrchr();

int FUN_00520450(int param_1)
{
    int aa;

    aa = strrchr(param_1, 0x20) + 1;
    if (aa == 1) {
        aa = param_1;
    }
    return aa;
}
