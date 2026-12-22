// MATCH: exact
// Oracle function at virtual address 0x00478e80.

extern char DAT_00692f74[];
extern int DAT_0069c998;
extern char DAT_0069eea0[];
extern char DAT_0069f050[];
extern char DAT_006b3d28;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00450770();
extern int FUN_00450ad0();
extern int FUN_00475ec0();
extern int FUN_00476390();
extern int FUN_00476ab0();
extern int FUN_00477ea0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00478e80(void)
{
    int local_3c_p;
    int local_38_b;
    int local_34_b;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_00477ea0();
        return;
    case 2:
        local_20_b = DAT_0069c998;
        DAT_0069c998--;
        if (local_20_b == 0) {
            DAT_0069c998 = 8;
        }
        FUN_0044ead0(0);
        return;
    case 3:
        local_24_b = DAT_0069c998;
        DAT_0069c998++;
        if (local_24_b == 8) {
            DAT_0069c998 = 0;
        }
        FUN_0044ead0(0);
        return;
    case 4:
    case 7:
    case 0xa:
        if (*(unsigned char *)(DAT_0069f050 + DAT_0069c998 + DAT_006dc7e0 * 0xe78) == 0x64) {
            FUN_00450770();
            LoadStringA(DAT_006f7348, 0x67, (int)DAT_006e8a00, 0xff);
            local_28_b = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1f2c, (int)DAT_006dace0, 0xff);
            local_2c_p = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, local_2c_p, local_28_b, 0);
        }
        else {
            local_4_l = (DAT_00717610 - 4) / 3;
            if (*(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + DAT_006dc7e0 * 0xe78 + local_4_l * 0x18) < 0x64 && FUN_00476ab0(DAT_006dc7e0, local_4_l) > 0) {
                (*(short *)(DAT_0069eea0 + local_4_l * 0x18 + DAT_006dc7e0 * 0xe78 + DAT_0069c998 * 2))++;
            }
            DAT_006b3d28 = 1;
            FUN_00475ec0(DAT_0069c998, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 5:
    case 8:
    case 0xb:
        if (*(unsigned char *)(DAT_0069f050 + DAT_0069c998 + DAT_006dc7e0 * 0xe78) == 0x64) {
            FUN_00450770();
            LoadStringA(DAT_006f7348, 0x67, (int)DAT_006e8a00, 0xff);
            local_30_b = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1f2c, (int)DAT_006dace0, 0xff);
            local_34_b = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, local_34_b, local_30_b, 0);
        }
        else {
            local_4_l = (DAT_00717610 - 5) / 3;
            if (*(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + DAT_006dc7e0 * 0xe78 + local_4_l * 0x18) > 0) {
                (*(short *)(DAT_0069eea0 + local_4_l * 0x18 + DAT_006dc7e0 * 0xe78 + DAT_0069c998 * 2))--;
            }
            DAT_006b3d28 = 1;
            FUN_00475ec0(DAT_0069c998, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 6:
    case 9:
    case 0xc:
        if (*(unsigned char *)(DAT_0069f050 + DAT_0069c998 + DAT_006dc7e0 * 0xe78) == 0x64) {
            FUN_00450770();
            LoadStringA(DAT_006f7348, 0x67, (int)DAT_006e8a00, 0xff);
            local_38_b = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1f2c, (int)DAT_006dace0, 0xff);
            local_3c_p = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, local_3c_p, local_38_b, 0);
            return;
        }
        local_4_l = (DAT_00717610 - 6) / 3;
        local_1c_a = DAT_006be730 - (*(int *)(DAT_00692f74 + (DAT_00717610 << 6)) + 4);
        local_14_b = FUN_00476ab0(DAT_006dc7e0, local_4_l);
        local_10_f = *(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + DAT_006dc7e0 * 0xe78 + local_4_l * 0x18);
        local_18_b = (DAT_00717610 - 6) / 3;
        local_c_g = 0x82;
        local_8 = local_18_b * 0x14 + 0x82;
        local_1c_a = local_1c_a > 0 ? local_1c_a : 0;
        if (local_1c_a - local_10_f > local_14_b) {
            local_1c_a = local_10_f + local_14_b;
        }
        *(short *)(DAT_0069eea0 + DAT_0069c998 * 2 + DAT_006dc7e0 * 0xe78 + local_4_l * 0x18) = local_1c_a;
        FUN_00475ec0(DAT_0069c998, local_4_l, 2);
        FUN_00476390(local_4_l, 1);
        DAT_006b3d28 = 1;
        return;
        break;
    default:
        FUN_00450ad0();
        return;
    }
}
