// MATCH: exact
// Oracle function at virtual address 0x0047d350.

extern short DAT_0069eb24;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_007181f0;
extern unsigned char DAT_00718480;

unsigned int FUN_0047d350(int param_1, int param_2, int param_3)
{
    unsigned int local_4c;
    int local_48 [17];

    local_48[0] = 0x8c;
    local_48[1] = 0x87;
    local_48[2] = 0x82;
    local_48[3] = 0x7d;
    local_48[4] = 0x78;
    local_48[5] = 0x73;
    local_48[6] = 0x6e;
    local_48[7] = 0x69;
    local_48[8] = 100;
    local_48[9] = 100;
    local_48[10] = 100;
    local_48[0xb] = 0x5f;
    local_48[0xc] = 0x5f;
    local_48[0xd] = 0x5a;
    local_48[0xe] = 0x5a;
    local_48[0xf] = 0x5a;
    local_48[0x10] = 0x5a;
    local_4c = *(int *)(&DAT_007181f0 + param_2 * 4) * param_3 * 1000;
    if (5 < DAT_0069eb24) {
        if (((&DAT_00718480)[param_2] & 8) != 0) {
            local_4c = local_48[0x10 - (unsigned int)(unsigned char)(&DAT_0069f2a6)[param_1 * 0xe78]] * local_4c;
        }
        else {
            local_4c = local_48[(unsigned char)(&DAT_0069f2a6)[param_1 * 0xe78]] * local_4c;
        }
        local_4c = local_4c / 100;
    }
    return local_4c;
}
