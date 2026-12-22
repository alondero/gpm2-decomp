// MATCH: exact
// Oracle function at virtual address 0x0044bad0.

extern int DAT_00548778;
extern char DAT_005487c0[];
extern int DAT_0054e6c0;
extern int DAT_0054e7f2;
extern int DAT_0054e7f6;
extern char DAT_00692f9c[];
extern int DAT_006973dc;
extern char DAT_0069c8d0[];
extern int DAT_0069c994;
extern char DAT_0069c9b0[];
extern int DAT_006be744;
extern char DAT_006dace0[];
extern char DAT_006e5724[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_00717480[];
extern int DAT_00717610;
struct block_16 { char bytes[16]; };
extern int FUN_00406e20();
extern int FUN_0043b8a0();
extern int FUN_00446c30();
extern int FUN_0044c8e0();
extern int FUN_0044d760();
extern int FUN_004fce80();
extern int FUN_00509e50();
extern int FUN_0050ab10();
extern int FUN_0050ab30();
extern int FUN_00538320();
extern int FUN_005386a0();
extern int FUN_00538730();
extern int FUN_005387b0();
__declspec(dllimport) int __stdcall GetComputerNameA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _strnicmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();
extern int strstr();

void FUN_0044bad0(void)
{
    int local_e4_h;
    int local_e0_h;
    int local_dc_f;
    int local_d8_h;
    int local_d4_h;
    char local_d0_h[200];
    int local_8;
    int local_4_l;

    if (DAT_006e8ef0 == 0xa) {
        local_dc_f = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        local_dc_f = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    if (local_dc_f == 0xa) {
        local_d4_h = DAT_0069c994;
        local_d4_h++;
        if ((local_d4_h + 0) >= DAT_006973dc) {
            local_d4_h = 0;
        }
        DAT_00715090 = local_d4_h + 5;
        FUN_0044bad0();
        DAT_0069c994 = local_d4_h;
    }
    else {
        if (DAT_00715090 >= 0 && DAT_00715090 <= 2) {
            if (DAT_00715090 != 0 && *(int *)(DAT_0069c8d0 + DAT_0069c994 * 4) != 0) {
                *(struct block_16 *)DAT_005487c0 = *(struct block_16 *)(*(int *)(DAT_0069c8d0 + DAT_0069c994 * 4));
                DAT_00548778 = (int)DAT_005487c0;
                DAT_0054e6c0 = DAT_0069c994;
                if (_strnicmp((int)(DAT_0069c9b0 + DAT_0069c994 * 0x32), "Modem", 3) == 0) {
                    DAT_0054e7f2 = 0;
                }
                else {
                    if (_strnicmp((int)(DAT_0069c9b0 + DAT_0069c994 * 0x32), "Serial", 3) == 0) {
                        DAT_0054e7f2 = 1;
                    }
                    else {
                        if (_strnicmp((int)(DAT_0069c9b0 + DAT_0069c994 * 0x32), "IPX", 3) == 0) {
                            DAT_0054e7f2 = 2;
                        }
                        else {
                            if (strstr((int)(DAT_0069c9b0 + DAT_0069c994 * 0x32), "TCP", 3) != 0) {
                                DAT_0054e7f2 = 3;
                            }
                        }
                    }
                }
                DAT_0054e7f6 = 0x7530;
            }
            for (local_d4_h = 0; (local_d4_h + 0) < DAT_006973dc; local_d4_h++) {
                free(*(int *)(DAT_0069c8d0 + local_d4_h * 4));
            }
        }
        switch (DAT_00715090) {
        case 0:
            FUN_00406e20(4);
            FUN_0043b8a0();
            return;
        case 1:
            local_d4_h = 0;
            FUN_00509e50(0x7f02);
            FUN_0050ab10();
            if (FUN_005386a0() != 0) {
                local_d8_h = FUN_00538320();
                local_d8_h -= 0x12;
                local_d8_h -= 0xa;
                if ((unsigned int)DAT_0054e7f6 > local_d8_h) {
                    DAT_0054e7f6 = local_d8_h;
                }
                FUN_00509e50(0x7f02);
                if (FUN_005387b0((int)DAT_00717480, 0) != 0) {
                    FUN_004fce80();
                    local_d4_h = 1;
                }
                else {
                    FUN_00538730();
                    FUN_0050ab30();
                    FUN_00509e50(0x7f00);
                }
            }
            else {
                FUN_0050ab30();
                FUN_00538730();
                FUN_00406e20(4);
                FUN_0043b8a0();
            }
            if (local_d4_h == 0) {
                LoadStringA(DAT_006f7348, 0x3e99, (int)DAT_006dace0, 0xff);
                local_e0_h = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, local_e0_h, "Grand Prix Manager 2", 0);
            }
            return;
        case 2:
            local_d4_h = 0;
            strcpy((int)local_d0_h, "GPM2 - ");
            local_4_l = 0xc8 - strlen((int)local_d0_h);
            GetComputerNameA(strchr((int)local_d0_h, 0), (int)&local_4_l);
            if (FUN_005386a0() != 0) {
                local_d8_h = FUN_00538320();
                local_d8_h -= 0x12;
                local_d8_h -= 0xa;
                if ((unsigned int)DAT_0054e7f6 > local_d8_h) {
                    DAT_0054e7f6 = local_d8_h;
                }
                if (FUN_005387b0((int)local_d0_h, 1) != 0) {
                    FUN_004fce80();
                    FUN_0044c8e0();
                    local_d4_h = 1;
                }
            }
            else {
                FUN_00406e20(4);
                FUN_0043b8a0();
            }
            if (local_d4_h == 0) {
                LoadStringA(DAT_006f7348, 0x3e99, (int)DAT_006dace0, 0xff);
                local_e4_h = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, local_e4_h, "Grand Prix Manager 2", 0);
                FUN_00538730();
            }
            return;
        default:
            if (DAT_00715090 - 5 != DAT_0069c994) {
                local_8 = DAT_0069c994;
                DAT_0069c994 = DAT_00715090 - 5;
                FUN_00446c30(*(int *)(DAT_006e5724 + (local_8 + 5 << 6)), local_8 * 0x1e + DAT_006be744 + 0x20, 5, 0, 0x3a9a, local_8, 1);
                FUN_00446c30(*(int *)(DAT_006e5724 + (DAT_0069c994 + 5 << 6)), DAT_0069c994 * 0x1e + DAT_006be744 + 0x20, 5, 1, 0x3a9a, DAT_0069c994, 1);
            }
            return;
        }
    }
}
