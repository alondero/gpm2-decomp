// MATCH: exact
// Oracle function at virtual address 0x00430b50.

int FUN_00430bb0(int param_1, int param_2);

void FUN_00430b50(void)
{
    int local_c;
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        for (local_c = 0; local_c < 3; local_c = local_c + 1) {
            FUN_00430bb0(local_8, local_c);
        }
    }
}
