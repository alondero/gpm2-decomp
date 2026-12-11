// MATCH: exact
// Oracle function at virtual address 0x00444db0. Workflow: docs/MATCHING.md

extern int DAT_00717610;
void FUN_00444fd0();

void FUN_00444db0()
{
    switch (DAT_00717610) {
    case 1:
        FUN_00444fd0();
        break;
    }
}
