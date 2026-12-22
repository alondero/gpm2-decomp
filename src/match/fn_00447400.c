// MATCH: exact
// Oracle function at virtual address 0x00447400.

extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069eb33[];
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00713cf0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_0043cc80();
extern int FUN_00443f30();
extern int FUN_00447270();
extern int FUN_00447300();
extern int FUN_00450160();
extern int FUN_00450270();
extern int FUN_00451620();

void FUN_00447400(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    _f.local_4 = DAT_00713cf0;
    switch (DAT_00715090) {
    case 1:
        for (; _f.local_c < 0xd; _f.local_c++) {
            *(char *)(DAT_0069eb33 + _f.local_c * 0xe78) = *(char *)(_f.local_4);
            _f.local_4 += 4;
        }
    case 0:
        FUN_00406e20(4);
        if (DAT_00645d02 == 1) {
            FUN_00443f30();
        }
        else {
            if (DAT_00645d02 == 2) {
                FUN_0043cc80();
            }
        }
        return;
    case 2:
        _f.local_8 = DAT_0069c998;
        DAT_0069c998 = -1;
        if (DAT_006e8ef0 == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        FUN_00447300(_f.local_10, 1);
        FUN_00447300(_f.local_8, 1);
        DAT_0069c99c = 0;
        FUN_00447270(1);
        FUN_00450160(2, 0);
        FUN_00451620(2, 1);
        return;
    default:
        if (DAT_0069c99c == 0) {
            _f.local_8 = DAT_0069c998;
            if (DAT_006e8ef0 == 0xa) {
                DAT_0069c998 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                DAT_0069c998 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            FUN_00447300(_f.local_8, 1);
            FUN_00447300(DAT_0069c998, 1);
            DAT_0069c99c = 1;
            FUN_00447270(1);
            FUN_00450270(2, 1);
        }
        else {
            _f.local_8 = *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78);
            if (DAT_006e8ef0 == 0xa) {
                _f.local_14 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_14 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            *(char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) = *(char *)(DAT_0069eb33 + _f.local_14 * 0xe78);
            if (DAT_006e8ef0 == 0xa) {
                _f.local_18 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_18 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            *(char *)(DAT_0069eb33 + _f.local_18 * 0xe78) = (char)_f.local_8;
            _f.local_8 = DAT_0069c998;
            DAT_0069c998 = -1;
            if (DAT_006e8ef0 == 0xa) {
                _f.local_1c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_1c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            FUN_00447300(_f.local_1c, 1);
            FUN_00447300(_f.local_8, 1);
            DAT_0069c99c = 0;
            FUN_00447270(1);
            FUN_00450160(2, 0);
            FUN_00451620(2, 1);
        }
        return;
    }
}
