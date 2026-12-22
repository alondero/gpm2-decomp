// MATCH: exact
// Oracle function at virtual address 0x0046af70.

extern unsigned int DAT_00680f60;
extern unsigned int DAT_006e8ed0;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_0046af70(int param_1)
{
    if (param_1 != 0) {
        FUN_0049d850(8, 0xca, 0xe, 0xaa);
    }
    FUN_004091c0(1, 8, DAT_00680f60, 0x10, 0xc, DAT_006e8ed0 + 0x9060);
    if (param_1 != 0) {
        FUN_0044d6a0(8, 0xca, 0xe, 0xaa);
    }
}
