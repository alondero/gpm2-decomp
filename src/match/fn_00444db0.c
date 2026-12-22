// MATCH: exact
// Oracle function at virtual address 0x00444db0.

extern int active_control;
void FUN_00444fd0();

void FUN_00444db0()
{
    switch (active_control) {
    case 1:
        FUN_00444fd0();
        break;
    }
}
