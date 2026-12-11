// MATCH: exact
// Oracle function at virtual address 0x004a20c0. Workflow: docs/MATCHING.md

void FUN_004f5540();
int FUN_004112e0();
void FUN_004a2100();
void FUN_004f55b0();

void FUN_004a20c0(void (*param_1)(), int param_2)
{
    FUN_004f5540();
    if (FUN_004112e0() != 0) {
        FUN_004a2100(param_1);
    } else {
        (*param_1)();
    }
    if (param_2 != 0) {
        FUN_004f55b0();
    }
}
