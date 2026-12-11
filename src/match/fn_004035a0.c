// MATCH: exact
// Oracle function at virtual address 0x004035a0. Workflow: docs/MATCHING.md

int rand();

int FUN_004035a0(int param_1)
{
    int aa;
    int bb;

    bb = 0x7fff;
    aa = 0;
    if (param_1 < 2) {
        return 0;
    }
    bb++;
    if (bb < 1) {
        return 0;
    }
    aa = rand();
    bb = aa * param_1 / bb;
    aa = bb;
    if (aa < 0) {
        return 0;
    }
    if (aa >= param_1) {
        return 0;
    }
    return aa;
}
