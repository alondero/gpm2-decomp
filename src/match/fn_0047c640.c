// MATCH: exact
// Oracle function at virtual address 0x0047c640. Workflow: docs/MATCHING.md

extern int DAT_00715090;
void FUN_00406e20();
void FUN_0047a9f0();

void FUN_0047c640()
{
    if (DAT_00715090 != 0) {
        FUN_00406e20(4);
        FUN_0047a9f0();
    } else {
        FUN_00406e20(0);
    }
}
