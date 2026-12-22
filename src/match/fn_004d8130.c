// MATCH: exact
// Oracle function at virtual address 0x004d8130.

extern char DAT_005beb90;
int disable_control(int param_1);
int enable_control(int param_1, int param_2);
int abs();

void FUN_004d8130(int param_1, int param_2, unsigned int param_3)
{
    if ((abs((int)*(short *)(&DAT_005beb90 + (param_1 + 0) * 0xb7c + (param_2 + 0) * 0x2a)) != 4) || (*(int *)(&DAT_005beb90 + (param_1 + 0) * 0xb7c + (param_2 + 0) * 0x2a + 2) != 0)) {
        disable_control(param_3);
    }
    else {
        enable_control(param_3, 0);
    }
}
