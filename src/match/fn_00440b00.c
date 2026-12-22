// MATCH: exact
// Oracle function at virtual address 0x00440b00.

extern char DAT_00692f9c[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069d240[];
extern char DAT_0069dc50[];
extern char DAT_0069def0[];
extern char DAT_0069defd[];
extern char DAT_0069e890[];
extern char DAT_006ac4e0[];
extern char DAT_006aceb0[];
extern char DAT_006ad150[];
extern char DAT_006b10e0[];
extern char DAT_006b30e0[];
extern char DAT_006b3d30[];
extern char DAT_006b60d0[];
extern int DAT_006be734;
extern char DAT_006dd500[];
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern char DAT_00717160[];
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_00409ad0();
extern int FUN_0043cf50();
extern int FUN_00440850();
extern int FUN_00441060();
extern int FUN_0046f700();
extern int FUN_004ac150();
extern int strcpy();

void FUN_00440b00(void)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0x14;
    if (DAT_0069c998 == 5) {
        _f.local_8 = 0x22;
    }
    else {
        _f.local_8 = 0x10;
    }
    DAT_0069c99c = (DAT_006be734 - 0x4e) / _f.local_c;
    switch (DAT_00715090) {
    case -1:
        if (DAT_0069c998 == 5) {
            FUN_0046f700(2, 0x21);
        }
        else {
            FUN_0046f700(3, 0xf);
        }
        return;
    case 1:
        FUN_004ac150(9, (int)DAT_00717160);
    case 0:
        FUN_00406e20(4);
        FUN_0043cf50();
        return;
    case 2:
        if (DAT_0069c998 != 5) {
            if (DAT_0069c99c < 0xd) {
                FUN_00406e20(4);
                FUN_00441060();
                return;
            }
            else {
                return;
            }
        }
    default:
        if ((DAT_006e8ef0 == 0xa ? *(int *)(DAT_006e574c + (DAT_00715090 << 6)) : *(int *)(DAT_00692f9c + (DAT_00717610 << 6))) == 1 || (DAT_006e8ef0 == 0xa ? *(int *)(DAT_006e574c + (DAT_00715090 << 6)) : *(int *)(DAT_00692f9c + (DAT_00717610 << 6))) == 2) {
            _f.local_10 = (DAT_00715090 - _f.local_8) / 2;
            switch (DAT_0069c998) {
            case 1:
                _f.local_4 = (int)(DAT_006b3d30 + _f.local_10 * 0x4c + 0x10);
                break;
            case 2:
                _f.local_4 = (int)(DAT_006ac4e0 + _f.local_10 * 0x4c + 0x10);
                break;
            case 3:
                _f.local_4 = (int)(DAT_006ad150 + _f.local_10 * 0x4c + 0x10);
                break;
            case 4:
                _f.local_4 = (int)(DAT_0069d240 + _f.local_10 * 0x4e + 0x10);
                break;
            case 5:
                _f.local_4 = (int)(DAT_0069def0 + (_f.local_10 << 5) + 0x11);
                break;
            }
            if ((DAT_006e8ef0 == 0xa ? *(int *)(DAT_006e574c + (DAT_00715090 << 6)) : *(int *)(DAT_00692f9c + (DAT_00717610 << 6))) == 1 && *(unsigned char *)(_f.local_4) > 0) {
                (*(char *)(_f.local_4))--;
            }
            else {
                if ((DAT_006e8ef0 == 0xa ? *(int *)(DAT_006e574c + (DAT_00715090 << 6)) : *(int *)(DAT_00692f9c + (DAT_00717610 << 6))) == 2 && *(unsigned char *)(_f.local_4) < 9) {
                    (*(char *)(_f.local_4))++;
                }
            }
            _f.local_10 <<= 1;
            _f.local_10 += _f.local_8;
            FUN_00409ad0(*(int *)(DAT_006e5724 + (_f.local_10 << 6)) + 0x14, *(int *)(DAT_006e5728 + (_f.local_10 << 6)), 0x50, 0x14, 0x400);
            FUN_00440850((_f.local_10 - _f.local_8) / 2, 1);
        }
        else {
            if (DAT_0069c998 == 5) {
                _f.local_10 = DAT_00715090 - 2 >> 1;
                DAT_00715090 = _f.local_10 * 2 + 2;
            }
            else {
                _f.local_10 = DAT_00715090 - 3;
            }
            switch (DAT_0069c998) {
            case 1:
                strcpy((int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + _f.local_10 * 0x4c) * 0x14), (int)(DAT_006dd500 + DAT_00715090 * 0x32));
                break;
            case 2:
                strcpy((int)(DAT_006aceb0 + *(char *)(DAT_006ac4e0 + _f.local_10 * 0x4c) * 0x14), (int)(DAT_006dd500 + DAT_00715090 * 0x32));
                break;
            case 3:
                strcpy((int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + _f.local_10 * 0x4c) * 0x14), (int)(DAT_006dd500 + DAT_00715090 * 0x32));
                break;
            case 4:
                strcpy((int)(DAT_006b30e0 + *(char *)(DAT_0069d240 + _f.local_10 * 0x4e) * 0x14), (int)(DAT_006dd500 + DAT_00715090 * 0x32));
                break;
            case 5:
                strcpy((int)(DAT_0069e890 + *(char *)(DAT_0069def0 + (_f.local_10 << 5)) * 0x14), (int)(DAT_006dd500 + DAT_00715090 * 0x32));
                strcpy((int)(DAT_006b60d0 + *(char *)(DAT_0069defd + (_f.local_10 << 5)) * 0x14), (int)(DAT_006dd500 + (DAT_00715090 + 1) * 0x32));
                break;
            }
        }
        return;
    }
}
