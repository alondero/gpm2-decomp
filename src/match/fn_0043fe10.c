// MATCH: exact
// Oracle function at virtual address 0x0043fe10.

int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int FUN_0043fe60(unsigned int param_1, int param_2);

void FUN_0043fe10(void)
{
    int local_8;

    FUN_0040bd30(99);
    FUN_00411340(1);
    for (local_8 = 0; local_8 < 0x18; local_8 = local_8 + 1) {
        FUN_0043fe60(local_8, 0);
    }
}
