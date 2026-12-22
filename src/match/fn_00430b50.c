// MATCH: exact
// Oracle function at virtual address 0x00430b50.

int FUN_00430bb0(int team, int seat);

void FUN_00430b50(void)
{
    int j;
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        for (j = 0; j < 3; j = j + 1) {
            FUN_00430bb0(i, j);
        }
    }
}
