// MATCH: exact
// Oracle function at virtual address 0x004079d0. Workflow: docs/MATCHING.md

extern int DAT_00713d38;
extern int DAT_00713d3c;
extern int DAT_00715068;
extern int DAT_0071506c;

void FUN_004079d0(int param_1)
{
    int mode;

    if ((param_1 & 2) != 0) {
        mode = 2;
    }
    else {
        mode = 4;
    }
    param_1 &= ~2;
    if ((param_1 == 0) && (DAT_00715068 != 0)) {
        ((void (*)(int))DAT_00713d38)(mode);
    }
    else if ((param_1 == 1) && (DAT_0071506c != 0)) {
        ((void (*)(int))DAT_00713d3c)(mode);
    }
}
