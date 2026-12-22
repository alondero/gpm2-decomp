// MATCH: exact
// Oracle function at virtual address 0x00443340.

int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_00443340(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4,
    unsigned int param_5)
{
    int result;
    int height;

    result = FUN_00407d40(param_1, 0);
    height = 0x10;
    FUN_00409ad0(param_2, param_3, param_4, height, param_5);
    param_4 = result <= param_4 ? param_4 : result;
    FUN_004039a0(param_1, param_2, param_3, 0);
    return;
}
