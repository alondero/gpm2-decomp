// MATCH: exact
// Oracle function at virtual address 0x004a8310.

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645fe4;
extern unsigned char DAT_0069cbb0;
extern unsigned char DAT_006b1ca0;
extern unsigned char DAT_006b3380;
unsigned int FUN_00522c70(int param_1);

void FUN_004a8310(void)
{
    int local_c;
    int local_8;

    local_c = 0;
    if (DAT_0057b2ee != 0) {
        local_8 = 0x200;
    }
    else {
        local_8 = 0;
    }
    for (local_c = 0; local_c < 0x1a; local_c = local_c + 1) {
        *(unsigned short *)(local_c * 0x606 + 0x74 + DAT_00638ba8) = local_8;
    }
    if (DAT_0057b2ee != 0) {
        DAT_00645fe4 = 0;
    }
    FUN_00522c70(&DAT_0069cbb0);
    FUN_00522c70(&DAT_006b1ca0);
    FUN_00522c70(&DAT_006b3380);
}
