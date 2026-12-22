// MATCH: exact
// Oracle function at virtual address 0x004281c0.

#include "staff.h"
#include "driver.h"

extern char DAT_00428990[];
extern char DAT_004289f0[];
extern char DAT_00428a40[];
extern char DAT_00429170[];
extern int DAT_0069c920;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069d24e[];
extern char DAT_0069dc50[];
extern char DAT_006ac4ee[];
extern char DAT_006aceb0[];
extern char DAT_006ad15e[];
extern char DAT_006b10e0[];
extern char DAT_006b30e0[];
extern char DAT_006b3d3e[];
extern int DAT_006b7414;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern char DAT_006b7574;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00405f00();
extern int FUN_00406770();
extern int FUN_004087b0();
extern int FUN_00413200();
extern int FUN_00418e90();
extern int FUN_004290b0();
extern int FUN_00429720();
extern int FUN_004297a0();
extern int FUN_00429910();
extern int FUN_004417d0();
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004281c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        char local_160[352];
    } _f;
#pragma pack(pop)

    switch (DAT_006e9328) {
    case 4:
        DAT_0069c920 = (int)(DAT_006b10e0 + (char)designers[DAT_0069c994].id * 0x14);
        DAT_006b7414 = designers[DAT_0069c994].salary;
        _f.local_168 = designers[DAT_0069c994].contract_left;
        DAT_006b7574 = *(char *)(DAT_006b3d3e + DAT_0069c994 * 0x4c);
        break;
    case 5:
        DAT_0069c920 = (int)(DAT_006aceb0 + (char)engineers[DAT_0069c994].id * 0x14);
        DAT_006b7414 = engineers[DAT_0069c994].salary;
        _f.local_168 = engineers[DAT_0069c994].contract_left;
        DAT_006b7574 = *(char *)(DAT_006ac4ee + DAT_0069c994 * 0x4c);
        break;
    case 6:
        DAT_0069c920 = (int)(DAT_0069dc50 + (char)mechanics[DAT_0069c994].id * 0x14);
        DAT_006b7414 = mechanics[DAT_0069c994].salary;
        _f.local_168 = mechanics[DAT_0069c994].contract_left;
        DAT_006b7574 = *(char *)(DAT_006ad15e + DAT_0069c994 * 0x4c);
        break;
    case 7:
        DAT_0069c920 = (int)(DAT_006b30e0 + (char)commercial_managers[DAT_0069c994].id * 0x14);
        DAT_006b7414 = commercial_managers[DAT_0069c994].salary;
        _f.local_168 = commercial_managers[DAT_0069c994].contract_left;
        DAT_006b7574 = *(char *)(DAT_0069d24e + DAT_0069c994 * 0x4e);
        break;
    }
    if (DAT_006e9328 == 8) {
        DAT_006b7424 = DAT_0069c994;
        DAT_006b7568 = FUN_004417d0(DAT_006dc7e0, DAT_0069c99c) - 1;
        if (DAT_006b7568 >= 0) {
            DAT_0069c920 = FUN_004087b0(DAT_006b7568);
        }
        if (DAT_006b7568 >= 0 && drivers[DAT_006b7424].contract_races_left <= 0 && drivers[DAT_006b7568].contract_races_left <= 0) {
            FUN_00429910();
            FUN_00413200();
        }
        else {
            if (DAT_006b7568 >= 0) {
                if (drivers[DAT_006b7568].team == DAT_006dc7e0) {
                    DAT_006b7414 = 0;
                    if (drivers[DAT_006b7568].contract_races > 0) {
                        DAT_006b7414 = FUN_00418e90(DAT_006b7568);
                    }
                    if (drivers[DAT_006b7424].team != 0xe && drivers[DAT_006b7424].contract_races > 0) {
                        DAT_006b7414 = (unsigned int)drivers[DAT_006b7424].salary / drivers[DAT_006b7424].contract_races * drivers[DAT_006b7424].contract_races_left + DAT_006b7414;
                    }
                    DAT_006b7414 = DAT_006b7414 / 0x3e8 * 0x3e8;
                }
                else {
                    DAT_006b7414 = 0;
                }
            }
            else {
                DAT_006b7414 = 0;
                DAT_0069c920 = 0;
            }
            if (DAT_006b7568 == -1 && FUN_00429720(DAT_006b7424) == 1) {
                LoadStringA(DAT_006f7348, 0x198d, (int)DAT_006dace0, 0xff);
                _f.local_16c = (int)DAT_006dace0;
                FUN_00405b30(_f.local_16c, 0x140, 0xc0, 0, (int)DAT_00428990, (int)DAT_004289f0);
                FUN_00405c90(0x10);
                FUN_00406770(0);
            }
            else {
                if (DAT_006b7568 != DAT_006b7424) {
                    LoadStringA(DAT_006f7348, 0x198d, (int)DAT_006dace0, 0xff);
                    _f.local_170 = (int)DAT_006dace0;
                    FUN_00405b30(_f.local_170, 0x140, 0xe0, 0, (int)DAT_00428a40, (int)DAT_00429170);
                    _f.local_164 = FUN_004290b0(DAT_006b7568);
                    if (DAT_006e8b04 != 0xe && FUN_00429720(DAT_006b7424) == 1) {
                        LoadStringA(DAT_006f7348, 0x12f4, (int)DAT_006dace0, 0xff);
                        _f.local_174 = (int)DAT_006dace0;
                        FUN_00405f00(0, _f.local_174, 0, 0, 2, 0x79, 1, 0, 0x6000);
                        LoadStringA(DAT_006f7348, 0x12f5, (int)DAT_006dace0, 0xff);
                        _f.local_178 = (int)DAT_006dace0;
                        FUN_00405f00(0, _f.local_178, 0, 0, 2, 0x6e, 1, 0, 0x5000);
                        LoadStringA(DAT_006f7348, 0x12f1, (int)DAT_006dace0, 0xff);
                        _f.local_17c = (int)DAT_006dace0;
                        FUN_00405f00(0, _f.local_17c, 0, 0, 2, 0x63, 1, 0, 0x4100);
                    }
                    else {
                        LoadStringA(DAT_006f7348, 0x12f4, (int)DAT_006dace0, 0xff);
                        _f.local_180 = (int)DAT_006dace0;
                        FUN_00405f00(0, _f.local_180, 0, 0, 2, 0x79, 1, 0, 0x5000);
                        LoadStringA(DAT_006f7348, 0x12f5, (int)DAT_006dace0, 0xff);
                        _f.local_184 = (int)DAT_006dace0;
                        FUN_00405f00(0, _f.local_184, 0, 0, 2, 0x6e, 1, 0, 0x4100);
                    }
                    FUN_00406770(0);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x238e, (int)DAT_006dace0, 0xff);
                    _f.local_188 = (int)DAT_006dace0;
                    sprintf((int)_f.local_160, _f.local_188, FUN_004087b0(DAT_006b7424));
                    LoadStringA(DAT_006f7348, 0x1b6c, (int)DAT_006e8a00, 0xff);
                    _f.local_18c = (int)DAT_006e8a00;
                    FUN_0044d760(DAT_006e932c, (int)_f.local_160, _f.local_18c, 0);
                    FUN_004297a0();
                    FUN_00413200();
                }
            }
        }
    }
    else {
        FUN_00429910();
    }
}
