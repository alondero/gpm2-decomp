// MATCH: exact
// Oracle function at virtual address 0x0050a390. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
void FUN_00535a00();
void FUN_0050a3d0();

void FUN_0050a390()
{
    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2ee == 2) {
            FUN_00535a00();
        } else {
            FUN_0050a3d0();
        }
    }
}
