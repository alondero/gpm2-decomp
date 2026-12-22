// MATCH: exact
// Oracle function at virtual address 0x0047d490.

extern int DAT_0069c99c;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069ee10[];
extern char DAT_0069ee24[];
extern char DAT_0069ee74[];
extern char DAT_0069ee88[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007186a0[];
extern char DAT_007186a4[];
extern char DAT_007186a8[];
extern char DAT_007186ac[];
extern int FUN_004039a0();
extern int FUN_0044d6a0();
extern int FUN_004a61e0();
extern int FUN_004a63f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0047d490(int param_1)
{
    int local_98_a;
    int local_94_a;
    int local_90_a;
    int local_8c_p;
    int local_88_a;
    int local_84_a;
    int local_80_a;
    int local_7c_p;
    int local_78_a;
    int local_74_a;
    int local_70_a;
    char local_6c_p[100];
    int local_8;
    int local_4_l;

    local_8 = 0;
    local_4_l = 0;
    local_74_a = 0x11c;
    return;
    DAT_006dd4f8 = 0xdc;
    if (*(unsigned char *)(DAT_0069ee10 + DAT_0069c99c + DAT_006dc7e0 * 0xe78) == 0x1a) {
        LoadStringA(DAT_006f7348, 0x1fa8, (int)DAT_006dace0, 0xff);
        local_78_a = (int)DAT_006dace0;
        sprintf((int)local_6c_p, local_78_a, FUN_004a63f0((int)DAT_007186a0, *(int *)(DAT_0069ee24 + (DAT_0069c99c << 2) + DAT_006dc7e0 * 0xe78)));
        local_74_a += 0x10;
        FUN_004039a0((int)local_6c_p, 0x137, local_74_a, 0);
        LoadStringA(DAT_006f7348, 0x1faf, (int)DAT_006dace0, 0xff);
        local_7c_p = (int)DAT_006dace0;
        sprintf((int)local_6c_p, local_7c_p, *(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78), *(unsigned char *)(DAT_0069ee74 + DAT_0069c99c + DAT_006dc7e0 * 0xe78));
        local_74_a += 0x1e;
        FUN_004039a0((int)local_6c_p, 0x137, local_74_a, 0);
    }
    else {
        DAT_006dd4f8 = 0xdc;
        local_74_a += 0x10;
        LoadStringA(DAT_006f7348, 0x18cb, (int)DAT_006dace0, 0xff);
        local_80_a = (int)DAT_006dace0;
        FUN_004039a0(local_80_a, 0x137, local_74_a, 0);
        DAT_006dd4f8 = 0xb;
        local_74_a += 0x10;
        local_70_a = FUN_004a61e0((int)DAT_007186a4, *(int *)(DAT_0069ee24 + (DAT_0069c99c << 2) + DAT_006dc7e0 * 0xe78), 0x137, local_74_a, 0);
        DAT_006dd4f8 = 0xdc;
        if (*(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78) == 1) {
            LoadStringA(DAT_006f7348, 0x18cc, (int)DAT_006dace0, 0xff);
            local_84_a = (int)DAT_006dace0;
            FUN_004039a0(local_84_a, local_70_a, local_74_a, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x18cd, (int)DAT_006dace0, 0xff);
            local_88_a = (int)DAT_006dace0;
            FUN_004039a0(local_88_a, local_70_a, local_74_a, 0);
            DAT_006dd4f8 = 0xb;
            sprintf((int)local_6c_p, (int)DAT_007186a8, *(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78));
            local_74_a += 0x10;
            local_70_a = FUN_004039a0((int)local_6c_p, 0x137, local_74_a, 0);
            DAT_006dd4f8 = 0xdc;
            LoadStringA(DAT_006f7348, 0x18ce, (int)DAT_006dace0, 0xff);
            local_8c_p = (int)DAT_006dace0;
            FUN_004039a0(local_8c_p, local_70_a, local_74_a, 0);
        }
    }
    local_74_a = 0x14c;
    for (; local_8 < 0x14; local_8++) {
        if (*(unsigned char *)(DAT_0069ee10 + local_8 + DAT_006dc7e0 * 0xe78) < 0x1a && *(unsigned char *)(DAT_0069ee74 + local_8 + DAT_006dc7e0 * 0xe78) + DAT_0069eb24 < DAT_0069cf0c) {
            local_4_l += (int)((unsigned int)*(int *)(DAT_0069ee24 + (local_8 << 2) + DAT_006dc7e0 * 0xe78) / *(unsigned char *)(DAT_0069ee88 + local_8 + DAT_006dc7e0 * 0xe78) * *(unsigned char *)(DAT_0069ee74 + local_8 + DAT_006dc7e0 * 0xe78));
        }
    }
    DAT_006dd4f8 = 0x64;
    local_74_a += 0x10;
    LoadStringA(DAT_006f7348, 0x18cf, (int)DAT_006dace0, 0xff);
    local_90_a = (int)DAT_006dace0;
    FUN_004039a0(local_90_a, 0x137, local_74_a, 0);
    DAT_006dd4f8 = 0xb;
    local_74_a += 0x10;
    local_70_a = FUN_004a61e0((int)DAT_007186ac, local_4_l, 0x137, local_74_a, 0);
    DAT_006dd4f8 = 0x64;
    LoadStringA(DAT_006f7348, 0x18d0, (int)DAT_006dace0, 0xff);
    local_94_a = (int)DAT_006dace0;
    FUN_004039a0(local_94_a, local_70_a, local_74_a, 0);
    local_74_a += 0x10;
    LoadStringA(DAT_006f7348, 0x18d1, (int)DAT_006dace0, 0xff);
    local_98_a = (int)DAT_006dace0;
    FUN_004039a0(local_98_a, 0x137, local_74_a, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x137, 0x12c, 0xaa, 0x5c);
    }
}
