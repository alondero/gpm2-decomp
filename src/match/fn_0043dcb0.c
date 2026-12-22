// MATCH: exact
// Oracle function at virtual address 0x0043dcb0.

extern char DAT_00697430[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb32[];
extern int DAT_006be730;
extern int DAT_006be744;
extern int DAT_006e57a4;
extern int DAT_006e8eec;
extern int DAT_006f7344;
extern int DAT_00715090;
extern int FUN_00406e20();
extern int FUN_00407470();
extern int FUN_004091c0();
extern int FUN_0043cc80();
extern int FUN_0043dc10();
extern int FUN_00443f30();
extern int FUN_00446130();
extern int FUN_0044b000();

void FUN_0043dcb0(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = (DAT_006be730 - DAT_006e57a4) / 0x26;
    _f.local_4 = *(int *)DAT_00697430;
    switch (DAT_00715090) {
    case 0:
        *(char *)(DAT_0069eb32 + DAT_0069c994 * 0xe78) = *(char *)DAT_00697430;
    case 1:
        FUN_00406e20(4);
        if (DAT_0069c998 == 0) {
            FUN_0043cc80();
        }
        else {
            if (DAT_0069c998 == 1) {
                FUN_00443f30();
            }
            else {
                if (DAT_0069c998 == 2) {
                    FUN_00446130();
                }
            }
        }
        return;
    case 2:
        *(int *)DAT_00697430 = _f.local_8;
        break;
    case 3:
        *(int *)DAT_00697430 = _f.local_8 + 8;
        break;
    case 4:
        *(int *)DAT_00697430 = _f.local_8 + 0x10;
        break;
    case 5:
        *(int *)DAT_00697430 = _f.local_8 + 0x18;
        break;
    case 6:
        *(int *)DAT_00697430 = _f.local_8 + 0x20;
        break;
    case 7:
        if (*(int *)DAT_00697430 % 8 != 0) {
            (*(int *)DAT_00697430)--;
        }
        else {
            DAT_00715090 = 0;
        }
        break;
    case 8:
        if (*(int *)DAT_00697430 % 8 != 7) {
            (*(int *)DAT_00697430)++;
        }
        else {
            DAT_00715090 = 0;
        }
        break;
    case 9:
        if (*(int *)DAT_00697430 > 7) {
            *(int *)DAT_00697430 -= 8;
        }
        else {
            DAT_00715090 = 0;
        }
        break;
    case 0xa:
        if (*(int *)DAT_00697430 < 0x20) {
            *(int *)DAT_00697430 += 8;
        }
        else {
            DAT_00715090 = 0;
        }
        break;
    }
    if (DAT_00715090 != 0) {
        _f.local_10 = DAT_006e8eec + 0x19;
        _f.local_c = DAT_006be744 + 0x37;
        _f.local_14 = _f.local_4 % 8 * 0x26 + _f.local_10;
        _f.local_18 = _f.local_4 / 8 * 0x26 + _f.local_c;
        FUN_0044b000(_f.local_14 - 2, _f.local_18 - 2, 0x24, 0x24, 0x700);
        FUN_004091c0(_f.local_4, _f.local_14, _f.local_18, 0x20, 0x20, DAT_006f7344);
        _f.local_14 = *(int *)DAT_00697430 % 8 * 0x26 + _f.local_10;
        _f.local_18 = *(int *)DAT_00697430 / 8 * 0x26 + _f.local_c;
        FUN_0043dc10(_f.local_14 - 2, _f.local_18 - 2, 0x24, 0x24, 0xb);
        FUN_00407470();
    }
}
