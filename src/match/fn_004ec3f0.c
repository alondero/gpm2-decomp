// MATCH: exact
// Oracle function at virtual address 0x004ec3f0.

extern unsigned int active_control;
int FUN_00407920(void);
int FUN_004c3df0(void);

void FUN_004ec3f0(void)
{
    if (active_control != 0) {
        FUN_00407920();
        FUN_004c3df0();
    }
}
