// MATCH: exact
// Oracle function at virtual address 0x00446620.

int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int FUN_00446680(unsigned int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00446620(void)
{
    int local_8;

    local_8 = 0;
    FUN_0040bd30(99);
    FUN_00411340(0);
    FUN_0044ad40(2, 0xe, 1);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00446680(local_8, 0);
    }
}
