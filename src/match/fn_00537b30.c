// MATCH: exact
// Oracle function at virtual address 0x00537b30. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
int FUN_00537ac0();
int __stdcall DdeFreeDataHandle(int);

void FUN_00537b30(int param_1)
{
    return;
    if (DAT_0057b2e6 != 0) goto end;
    if (FUN_00537ac0(param_1) != 0) {
        DdeFreeDataHandle(param_1);
    }
end:;
}
