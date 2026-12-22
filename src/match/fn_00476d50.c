// MATCH: exact
// Oracle function at virtual address 0x00476d50.

extern char DAT_0069f050[];
struct block_8 { char bytes[8]; };
extern struct block_8 FUN_004c2d30();

int FUN_00476d50(int param_1, int param_2)
{
    int local_64_a;
    int local_60_b;
    int local_5c_p;
    int local_58_a;
    int local_54_b;
    int local_50_b;
    int local_4c_p;
    int local_48_b;
    int local_44_b;
    int local_40_b;
    short local_3c_p;
    int local_38_b;
    int local_34_b;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    short local_14_b;
    char local_10_f[4];
    short local_c_g;
    int local_8;
    short local_4_l;

    local_38_b = 0x3e8;
    local_34_b = 0x3e8;
    local_30_b = 0x7d0;
    local_2c_p = 0x32;
    local_28_b = 0xa;
    local_24_b = 0xc8;
    local_20_b = 0x15e;
    local_1c_a = 0x64;
    local_18_b = 0x1f4;
    local_64_a = 0x1f4;
    local_60_b = 0x1f4;
    local_5c_p = 0x1f4;
    local_58_a = 0xa;
    local_54_b = 5;
    local_50_b = 0x32;
    local_4c_p = 0x32;
    local_48_b = 0xa;
    local_44_b = 0x19;
    *(struct block_8 *)local_10_f = FUN_004c2d30(param_1, param_2);
    local_3c_p = *(short *)local_10_f + 1;
    local_4_l = local_c_g + 1;
    local_14_b = *(short *)((local_10_f + 2)) + 1;
    if (*(unsigned char *)(DAT_0069f050 + param_2 + param_1 * 0xe78) != 0) {
        *(short *)&local_8 = *(unsigned char *)(DAT_0069f050 + param_2 + param_1 * 0xe78) / 0xa * *(int *)((char *)&local_64_a + param_2 * 4) + *(int *)((char *)&local_38_b + param_2 * 4);
        local_40_b = (local_8 & 0xffff) * 0x64;
    }
    else {
        local_40_b = 0x3e8;
    }
    return local_40_b;
}
