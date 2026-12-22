// MATCH: exact
// Oracle function at virtual address 0x004415c0.

int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_004415c0(unsigned int param_1, unsigned int param_2)
{
    switch(param_1) {
    case 4:
        FUN_00441650(param_2);
        break;
    case 5:
        FUN_004416b0(param_2);
        break;
    case 6:
        FUN_00441710(param_2);
        break;
    case 7:
        FUN_00441770(param_2);
        break;
    }
}
