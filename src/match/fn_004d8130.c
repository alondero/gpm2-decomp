// MATCH: exact
// Oracle function at virtual address 0x004d8130.

extern char DAT_005beb90;
int FUN_00450010(int param_1);
int FUN_00450270(int param_1, int param_2);
int abs();

void FUN_004d8130(int param_1, int param_2, unsigned int param_3)
{
    if ((abs((int)*(short *)(&DAT_005beb90 + (param_1 + 0) * 0xb7c + (param_2 + 0) * 0x2a)) != 4) || (*(int *)(&DAT_005beb90 + (param_1 + 0) * 0xb7c + (param_2 + 0) * 0x2a + 2) != 0)) {
        FUN_00450010(param_3);
    }
    else {
        FUN_00450270(param_3, 0);
    }
}
