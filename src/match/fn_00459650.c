// MATCH: exact
// Oracle function at virtual address 0x00459650.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned short DAT_0069cefc;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_006b9560;
extern int DAT_006f7344;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00459650(unsigned int param_1, int param_2)
{
    int local_4c [18];

    local_4c[9] = 0x87;
    local_4c[10] = 300;
    local_4c[0xb] = 0x1d1;
    local_4c[0xc] = 0x87;
    local_4c[0xd] = 300;
    local_4c[0xe] = 0x1d1;
    local_4c[0xf] = 0x87;
    local_4c[0x10] = 300;
    local_4c[0x11] = 0x1d1;
    local_4c[0] = 0x78;
    local_4c[1] = 0x78;
    local_4c[2] = 0x78;
    local_4c[3] = 0xd7;
    local_4c[4] = 0xd7;
    local_4c[5] = 0xd7;
    local_4c[6] = 0x136;
    local_4c[7] = 0x136;
    local_4c[8] = 0x136;
    FUN_0049d850(local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x28);
    if ((&DAT_0069f050)[DAT_0069c994 * 0xe78 + param_1] != 0) {
        if (((&DAT_0069f050)[DAT_0069c994 * 0xe78 + param_1] != 0) &&
            ((1 << param_1 &
            (unsigned int)*(unsigned short *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0)) != 0)) {
            FUN_004091c0(1, local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x24, &DAT_006b9560);
        }
        else {
            FUN_004091c0(0, local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x24, &DAT_006b9560);
        }
    }
    if (DAT_0069cefc & 1 << param_1) {
        FUN_004091c0(3, local_4c[param_1 + 9] + 0x41, local_4c[param_1] + 2, 0x28, 0x2c, DAT_006f7344 + 15000
            );
    }
    else {
        FUN_0049d850(local_4c[param_1 + 9] + 0x41, local_4c[param_1] + 2, 0x26, 0x28);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(local_4c[param_1 + 9] - 0x28, local_4c[param_1] + 2, 0xbe, 0x46);
    }
}
