// MATCH: exact
// Oracle function at virtual address 0x0044b680.

extern int DAT_0054e6c0;
extern int DAT_0057b2ea;
extern int DAT_00589fc4;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_006be744;
extern char DAT_006e5724[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_0043b8a0();
extern int FUN_00446ac0();
extern int FUN_0044b210();
extern int FUN_0044b490();
extern int FUN_0044b5d0();
extern int FUN_0044c2b0();
extern int FUN_004fce80();
extern int FUN_005030d0();
extern int FUN_00503700();
extern int FUN_00504470();
extern int FUN_00504ca0();
extern int FUN_005050f0();
extern int FUN_00533ff0();

void FUN_0044b680(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_00715090 < 3) {
        if (DAT_0069c994 == 1) {
            switch (DAT_00715090) {
            case 0:
                FUN_00406e20(4);
                FUN_0043b8a0();
                return;
            case 1:
            case 2:
                DAT_00589fc4 = 0;
                DAT_0054e6c0 = 1;
                if (FUN_005030d0(DAT_00715090 == 2 ? 1 : 0) != 0) {
                    FUN_00406e20(4);
                    DAT_0057b2ea = 2;
                    FUN_0044c2b0();
                }
                else {
                    FUN_00406e20(4);
                    FUN_0044b210();
                }
                return;
            }
        }
        else {
            if (DAT_00715090 == 1) {
                FUN_00406e20(4);
                FUN_0043b8a0();
                return;
            }
        }
    }
    if (DAT_006e8ef0 == 0xa) {
        _f.local_8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    if (_f.local_8 == 0xa) {
        if (DAT_0069c994 == 1) {
            DAT_00715090 = 4;
        }
        else {
            DAT_00715090 = 3;
        }
        FUN_0044b680();
        return;
    }
    else {
        if (DAT_006e8ef0 == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_c == 0xb) {
            DAT_00715090 = 0;
            FUN_0044b680();
        }
    }
    switch (DAT_00715090) {
    case 0:
        DAT_00589fc4 = 0;
        switch (DAT_0069c994) {
        case 1:
            DAT_0054e6c0 = 1;
            if (FUN_005030d0(0) != 0) {
                DAT_0057b2ea = 2;
                FUN_0044c2b0();
            }
            else {
                FUN_0044b210();
            }
            break;
        case 2:
            DAT_0054e6c0 = 2;
            FUN_004fce80();
            _f.local_4 = FUN_00533ff0();
            switch (_f.local_4) {
            case 3:
                FUN_00504ca0();
                FUN_0043b8a0();
                break;
            case 0:
                FUN_00504ca0();
                break;
            case 1:
            case 2:
                FUN_005050f0();
                FUN_00504470(_f.local_4);
                break;
            }
            switch (_f.local_4) {
            case 1:
            case 3:
                break;
            case 2:
                break;
            default:
                FUN_00406e20(4);
                FUN_0044b210();
                break;
            }
            goto LAB_0044b97b;
            FUN_00406e20(4);
            FUN_0044b210();
        LAB_0044b97b:
            ;
            break;
        }
        return;
    case 1:
        FUN_00406e20(4);
        FUN_0043b8a0();
        return;
    case 3:
    case 4:
        if (DAT_00715090 - 2 != DAT_0069c994) {
            _f.local_4 = DAT_0069c994;
            DAT_0069c994 = DAT_00715090 - 2;
            FUN_00446ac0(*(int *)(DAT_006e5724 + (_f.local_4 + 2 << 6)), (_f.local_4 - 1) * 0x1e + DAT_006be744 + 0x20, 3, 0, 0x3a9a, _f.local_4 - 1, 1);
            FUN_00446ac0(*(int *)(DAT_006e5724 + (DAT_0069c994 + 2 << 6)), (DAT_0069c994 - 1) * 0x1e + DAT_006be744 + 0x20, 3, 1, 0x3a9a, DAT_0069c994 - 1, 1);
            FUN_0044b5d0(1);
            FUN_0044b490(1);
        }
        return;
    case 5:
        FUN_00503700(DAT_0069c994);
        return;
    }
}
