// MATCH: exact
// Oracle function at virtual address 0x0043c0e0.

extern int DAT_0069c994[1];
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern int DAT_006b7430;
extern int DAT_006be744;
extern int DAT_006e57a4;
extern int DAT_006e57ac;
extern int DAT_006e8eec;
extern short _DAT_00716256;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0043c0e0(int param_1, int param_2)
{
    struct {
        int row;
        int color;
        unsigned char table[8];
    } local_10;

    local_10.table[0] = 2;
    local_10.table[1] = 5;
    local_10.table[2] = 7;
    local_10.table[3] = 10;
    local_10.table[4] = 0xc;
    if (param_2 != 0) {
        FUN_00409ad0(DAT_006e8eec + 0x16, param_1 * 0x11 - -0x1e + DAT_006be744, 0x42, 0x10, 0x700);
    }
    local_10.row = (&DAT_006b7430)[param_1];
    if (((int)(unsigned int)local_10.table[_DAT_00716256] >= param_1) &&
        (param_1 >= (int)(local_10.table[_DAT_00716256] - 2))) {
        local_10.color = 100;
    }
    else {
        local_10.color = 0xb;
    }
    if (local_10.row == DAT_0069c994[0] + 0) {
        local_10.color = 0xdc;
    }
    FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[local_10.row * 0xe78] * 0x14,
        0x16, param_1 * 0x11 + 0x1e, 0, local_10.color);
    FUN_00405530(DAT_006e57a4, param_1 * 0x11 + DAT_006be744 + 0x2c, DAT_006e57ac,
        param_1 * 0x11 + DAT_006be744 + 0x2c, 0xe);
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0x16, param_1 * 0x11 - -0x1e + DAT_006be744, 0x42, 0x11);
    }
}
