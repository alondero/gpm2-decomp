// MATCH: exact
// Oracle function at virtual address 0x004a18f0.

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
int FUN_004a1850(void);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00520490(unsigned int param_1, int param_2);
int memcpy();
int memset();

void FUN_004a18f0(int param_1)
{
    int sVar1;
    unsigned int local_c;

    local_c = FUN_004c3230(0, (int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
        (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
        (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8), 0,
        (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
        (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
        (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
    if (DAT_0066dc37 == 5) {
        sVar1 = 2;
    }
    else {
        sVar1 = 0;
    }
    if (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) <= sVar1) {
        local_c = 0;
    }
    if (local_c == 1) {
        memcpy((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x19a),
            (void *)(param_1 * 0x606 + DAT_00638ba8 + 0x82), 0x118);
        memcpy((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x3ca),
            (void *)(param_1 * 0x606 + DAT_00638ba8 + 0x2b2), 0x118);
    }
    if (((DAT_0066e508 & 8) != 0) && (2 < *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))) {
        FUN_00520490(local_c, param_1);
    }
    *(unsigned short *)(param_1 * 0x606 + 0x80 + DAT_00638ba8) = 0;
    memset((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x82), 0, 0x118);
    memset((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x2b2), 0, 4);
    if (((DAT_0066e508 & 7) != 3) && (DAT_00645d00 == param_1)) {
        FUN_004a1850();
    }
}
