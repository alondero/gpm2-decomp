// MATCH: exact
// Oracle function at virtual address 0x0044f4e0. Workflow: docs/MATCHING.md

void FUN_00405af0();
void FUN_00407920();
void FUN_0044d670();

void FUN_0044f4e0(int param_1)
{
    FUN_00405af0(4);
    FUN_00407920();
    if ((param_1 & 4) == 0) {
        FUN_0044d670(0, 0, 0x280, 0x1cb);
    }
}
