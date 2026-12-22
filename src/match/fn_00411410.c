// MATCH: exact
// Oracle function at virtual address 0x00411410.

int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_00411410(int param_1, int param_2)
{
    if (7 < param_1) {
        param_1 = param_1 - 7;
    }
    FUN_00409ad0(param_1, 0, 1, 0x1cb, 0);
    FUN_00409ad0(param_1 + 1, 0, 5, 0x1cb, 0x100);
    FUN_00409ad0(param_1 + 6, 0, 1, 0x1cb, 0);
    FUN_00409ad0(param_1 + 7, 0, param_2, 0x1cb, 0x400);
    param_1 = param_1 + param_2 + 7;
    FUN_00409ad0(param_1, 0, 1, 0x1cb, 0x600);
    FUN_00409ad0(param_1 + 1, 0, 5, 0x1cb, 0x500);
    FUN_00409ad0(param_1 + 6, 0, 1, 0x1cb, 0x600);
}
