// MATCH: exact
// Oracle function at virtual address 0x00475390.

unsigned int FUN_00407a50(int param_1, int param_2);
int FUN_004752c0(int param_1, int param_2, int param_3);

void FUN_00475390(unsigned int param_1, int param_2, int param_3)
{
    FUN_004752c0(param_1, param_2, param_3);
    if (((param_2 <= 9) || (param_2 == 0x1c)) || (param_2 == 0x1e)) {
        FUN_00407a50(param_1, param_3);
        return;
    }
    else {
        FUN_00407a50(param_1, -param_3);
        return;
    }
}
