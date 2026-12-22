// MATCH: exact
// Oracle function at virtual address 0x00525320.

extern int DAT_0054dfc8;
extern char DAT_006811a0[];
extern char DAT_006811a6[];
extern char DAT_006811aa[];
extern int DAT_0054dfac;
extern char DAT_006811ac[];
extern int DAT_0068ec62;
extern char DAT_0068ec6e[];
extern char DAT_00690a10[];
extern char DAT_00692f9c[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern short DAT_00718778;
extern char DAT_0071c498[];
extern int FUN_00403510();
extern int FUN_0046f7d0();
extern int FUN_00480420();
extern int FUN_005242b0();
extern int FUN_005244d0();
extern int FUN_00524cf0();
extern int FUN_00525030();
extern int FUN_005250c0();
extern int atoi();
extern int sprintf();

void FUN_00525320(void)
{
    int local_98_a;
    int local_94_a;
    int local_90_a;
    short local_8c_p;
    int local_88_a;
    int local_84_a;
    int local_80_a;
    int local_7c_p;
    int local_78_a;
    int local_74_a;
    char local_70_a[100];
    int local_c_g;
    int local_8;
    int local_4_l;

    if (DAT_00717610 == -1) {
        FUN_0046f7d0(1, 2);
    }
    else {
        if (DAT_006e8ef0 == 0xa) {
            local_80_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            local_80_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        switch (local_80_a) {
        case 1:
            FUN_00480420();
            return;
        case 2:
            local_78_a = *(short *)(DAT_006811aa + DAT_0054dfc8 * 0xe);
            local_74_a = local_78_a - *(short *)(DAT_006811aa + DAT_0054dfac * 0xe);
            local_c_g = DAT_0054dfc8 + 1;
            local_4_l = local_c_g;
            if (local_74_a >= 0 || local_78_a >= 0x35b60) {
                while (*(short *)(DAT_006811aa + local_c_g * 0xe) >= local_78_a && local_4_l != local_c_g) {
                    local_c_g++;
                    if (*(short *)DAT_006811a0 <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            else {
                while (*(short *)(DAT_006811aa + local_c_g * 0xe) <= local_78_a && local_4_l != local_c_g) {
                    local_c_g++;
                    if (*(short *)DAT_006811a0 <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            DAT_0054dfac = DAT_0054dfc8;
            DAT_0054dfc8 = local_c_g;
            FUN_00524cf0(1);
            FUN_00525030();
            return;
        case 3:
            FUN_005242b0();
            FUN_00524cf0(1);
            FUN_005250c0(1);
            return;
        case 4:
            sprintf((int)local_70_a, (int)DAT_0071c498, DAT_00718778);
            FUN_00403510((int)local_70_a, (int)DAT_006811a0, 0xf63e);
            return;
        case 5:
        case 6:
            if (DAT_006e8ef0 == 0xa) {
                local_84_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                local_84_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (local_84_a == 5) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            (*(short *)(DAT_006811a6 + local_c_g * 0xe))++;
            if (*(short *)(DAT_006811a6 + local_c_g * 0xe) >= 0x10) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = 0;
            }
            FUN_005250c0(1);
            return;
        case 0x19:
        case 0x1a:
            if (DAT_006e8ef0 == 0xa) {
                local_88_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                local_88_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (local_88_a == 0x19) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            local_8c_p = *(short *)(DAT_006811a6 + local_c_g * 0xe);
            (*(short *)(DAT_006811a6 + local_c_g * 0xe))--;
            if (local_8c_p == 0) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = 0xf;
            }
            FUN_005250c0(1);
            return;
        case 7:
            local_78_a = atoi((int)(DAT_00690a10 + 0x32));
            *(short *)(DAT_006811aa + DAT_0054dfac * 0xe) = local_78_a;
            return;
        case 8:
            local_78_a = atoi((int)(DAT_00690a10 + 0x64));
            *(short *)(DAT_006811aa + DAT_0054dfc8 * 0xe) = local_78_a;
            return;
        case 9:
            local_8 = DAT_0054dfc8 - DAT_0054dfac;
            local_74_a = atoi((int)(DAT_00690a10 + 0x64)) - atoi((int)(DAT_00690a10 + 0x32));
            for (local_7c_p = 0; local_8 >= local_7c_p; local_7c_p++) {
                local_78_a = atoi((int)(DAT_00690a10 + 0x32)) + local_74_a * local_7c_p / local_8;
                *(short *)(DAT_006811aa + (DAT_0054dfac + local_7c_p) * 0xe) = local_78_a;
            }
            return;
        case 0xa:
        case 0xb:
            if (DAT_006e8ef0 == 0xa) {
                local_90_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                local_90_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (local_90_a == 0xa) {
                local_c_g = DAT_0054dfac;
            }
            else {
                local_c_g = DAT_0054dfc8;
            }
            *(short *)(DAT_006811ac + local_c_g * 0xe) = 1 - *(short *)(DAT_006811ac + local_c_g * 0xe);
            FUN_005250c0(1);
            return;
        case 0xc:
            for (local_c_g = 0; DAT_0068ec62 > local_c_g; local_c_g++) {
                *(short *)(DAT_0068ec6e + local_c_g * 0xe) <<= 1;
            }
            for (local_c_g = 0; *(short *)DAT_006811a0 > local_c_g; local_c_g++) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) <<= 1;
            }
            return;
        case 0xe:
            DAT_0054dfc8 = *(short *)DAT_006811a0;
            FUN_005250c0(1);
            FUN_00524cf0(1);
            return;
        case 0xf:
        case 0x10:
            if (DAT_006e8ef0 == 0xa) {
                local_94_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                local_94_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (local_94_a == 0xf) {
                local_78_a = *(short *)(DAT_006811a6 + DAT_0054dfac * 0xe);
            }
            else {
                local_78_a = *(short *)(DAT_006811a6 + DAT_0054dfc8 * 0xe);
            }
            for (local_c_g = DAT_0054dfac; local_c_g <= DAT_0054dfc8; local_c_g++) {
                *(short *)(DAT_006811a6 + local_c_g * 0xe) = local_78_a;
            }
            FUN_005250c0(1);
            return;
        case 0x11:
        case 0x12:
            if (DAT_006e8ef0 == 0xa) {
                local_98_a = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                local_98_a = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (local_98_a == 0x11) {
                local_78_a = *(short *)(DAT_006811ac + DAT_0054dfac * 0xe);
            }
            else {
                local_78_a = *(short *)(DAT_006811ac + DAT_0054dfc8 * 0xe);
            }
            for (local_c_g = DAT_0054dfac; local_c_g <= DAT_0054dfc8; local_c_g++) {
                *(short *)(DAT_006811ac + local_c_g * 0xe) = local_78_a;
            }
            FUN_005250c0(1);
            return;
        case 0x1e:
            FUN_005244d0();
            return;
        }
    }
}
