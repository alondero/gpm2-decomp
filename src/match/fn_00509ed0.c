// MATCH: exact
// Oracle function at virtual address 0x00509ed0.

extern int network_mode;
void FUN_00509f00();

void FUN_00509ed0()
{
    if (network_mode == 0x63 || network_mode == 1) {
        FUN_00509f00();
    }
}
