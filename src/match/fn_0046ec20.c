// MATCH: exact
// Oracle function at virtual address 0x0046ec20. Workflow: docs/MATCHING.md

extern int DAT_00695f00;
int FUN_004544d0();
int FUN_00457870();
void FUN_00453b20();
void FUN_00453a20();
void FUN_0044ea90();

void FUN_0046ec20()
{
    if (DAT_00695f00 == (int)FUN_004544d0) {
        FUN_00453b20();
    } else if (DAT_00695f00 == (int)FUN_00457870) {
        FUN_00453a20();
    }
    FUN_0044ea90(0);
}
