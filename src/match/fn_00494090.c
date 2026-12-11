// MATCH: exact
// Oracle function at virtual address 0x00494090. Workflow: docs/MATCHING.md

extern int DAT_00715090;
void FUN_00406e20();
void FUN_00509e50();

void FUN_00494090()
{
    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        FUN_00509e50(0x7f02);
        break;
    }
}
