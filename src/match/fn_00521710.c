// MATCH: exact
// Oracle function at virtual address 0x00521710.

extern int active_control;
void FUN_004e8650();

void FUN_00521710()
{
    if (active_control != 0) {
        FUN_004e8650();
    }
}
