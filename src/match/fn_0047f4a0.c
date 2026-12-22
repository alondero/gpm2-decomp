// MATCH: exact
// Oracle function at virtual address 0x0047f4a0.

extern int DAT_0067dc3c;
extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern char DAT_0069eb30[];
extern char DAT_006b3d28;
extern char DAT_006b7430[];
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0040b0a0();
extern int FUN_00450ad0();
extern int FUN_004793d0();
extern int FUN_0047c680();
extern int FUN_0047e8e0();
extern int FUN_0047f0a0();
extern int FUN_0047f1a0();
extern int FUN_0047f2a0();
extern int FUN_0047f320();
extern int FUN_0047f7e0();
extern int FUN_004e06a0();

void FUN_0047f4a0(void)
{
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    unsigned char local_10_f;
    char local_c_g;
    int local_8;
    int local_4_l;

    DAT_0067dc3c = 1;
    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_004e06a0(0x25);
        return;
    case 2:
        FUN_0047f7e0();
        return;
    case 3:
        FUN_004793d0();
        return;
    case 4:
        FUN_0047c680();
        return;
    case 5:
        FUN_0040b0a0();
        return;
    case 7:
        DAT_0069c994 -= 0xa;
        FUN_0047e8e0();
        return;
    case 6:
        DAT_0069c994 += 0xa;
        FUN_0047e8e0();
        return;
    case 8:
    case 9:
        DAT_006b3d28 = 1;
        local_8 = (int)(DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + 0x1ef);
        if (DAT_00717610 == 8) {
            if (*(unsigned char *)(local_8) < 0x64) {
                (*(char *)(local_8))++;
            }
        }
        else {
            if (*(unsigned char *)(local_8) > 0) {
                (*(char *)(local_8))--;
            }
        }
        FUN_0047f0a0(1);
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            local_20_b = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            local_20_b = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (local_20_b >= 0x64) {
            FUN_00450ad0();
        }
        else {
            DAT_006b3d28 = 1;
            local_4_l = (DAT_006be730 - *(int *)(DAT_00692f74 + (DAT_00717610 << 6))) - 0x19;
            local_14_b = (DAT_00717610 - 0xa) / 3;
            local_18_b = *(int *)(DAT_006b7430 + (DAT_0069c994 + local_14_b) * 4);
            local_8 = (int)(DAT_0069eb30 + local_18_b * 6 + DAT_006dc7e0 * 0xe78 + 0x100);
            local_c_g = *(char *)(local_8);
            switch (DAT_00717610 % 3) {
            case 1:
                if (*(unsigned char *)(local_8) < 0x64) {
                    local_1c_a = *(unsigned char *)(local_8) + 1;
                }
                else {
                    local_1c_a = 0x64;
                }
                break;
            case 2:
                if (*(unsigned char *)(local_8) > 0) {
                    local_1c_a = *(unsigned char *)(local_8) - 1;
                }
                else {
                    local_1c_a = 0;
                }
                break;
            case 0:
                local_1c_a = local_4_l;
                break;
            }
            local_10_f = FUN_0047f2a0(DAT_006dc7e0) + *(unsigned char *)(local_8);
            local_1c_a = (local_10_f < local_1c_a ? local_10_f : local_1c_a) > 0 ? (local_10_f < local_1c_a ? local_10_f : local_1c_a) : 0;
            if (local_10_f - local_1c_a > 0) {
                *(char *)(local_8) = (char)local_1c_a;
            }
            else {
                *(char *)(local_8) = (char)local_10_f;
            }
            FUN_0047f320(local_14_b, 1);
            FUN_0047f1a0(1);
        }
        return;
    }
}
