// MATCH: exact
// Oracle function at virtual address 0x00445e60.

extern int DAT_0069c994;
extern char DAT_0069c998[];
extern char DAT_0069c99c[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern int DAT_006be734;
extern int DAT_00713cf0;
extern int DAT_00715090;
extern int FUN_00406e20();
extern int FUN_0043cf50();
extern int FUN_004417d0();
extern int FUN_00445c10();
extern int FUN_00445cf0();
extern int FUN_00450160();
extern int FUN_00450270();

void FUN_00445e60(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        unsigned char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = DAT_006be734 - 0x7f >> 4;
    _f.local_8 = DAT_00713cf0;
    _f.local_c = 0;
    _f.local_10 = _f.local_10 > 0 ? _f.local_10 : 0;
    switch (DAT_00715090) {
    case 1:
        for (; _f.local_c < 0x4e; _f.local_c++) {
            *(char *)(DAT_006adb21 + _f.local_c * 0xae) = *(char *)(_f.local_8);
            _f.local_8++;
            *(char *)(DAT_006adb22 + _f.local_c * 0xae) = *(char *)(_f.local_8);
            _f.local_8++;
        }
    case 0:
        DAT_0069c994 = 0;
        FUN_00406e20(4);
        FUN_0043cf50();
        return;
    case 2:
        DAT_0069c994 = 0;
        FUN_00450160(2, 1);
        FUN_00445cf0(*(int *)DAT_0069c99c, *(int *)DAT_0069c99c, *(int *)DAT_0069c998, 0xb, 0, 1);
        FUN_00445c10(1);
        return;
    default:
        if (_f.local_10 < 0xd) {
            if (DAT_0069c994 == 0) {
                DAT_0069c994 = 1;
                *(int *)DAT_0069c998 = DAT_00715090 - 3;
                *(int *)DAT_0069c99c = _f.local_10;
                FUN_00450270(2, 1);
                FUN_00445cf0(*(int *)DAT_0069c99c, *(int *)DAT_0069c99c, *(int *)DAT_0069c998, 0xdc, 0, 1);
                FUN_00445c10(1);
            }
            else {
                DAT_0069c994 = 0;
                _f.local_4 = FUN_004417d0(*(int *)DAT_0069c99c, *(int *)DAT_0069c998);
                _f.local_14 = FUN_004417d0(_f.local_10, DAT_00715090 - 3);
                if (_f.local_4 != 0) {
                    *(char *)(DAT_006adb21 + (_f.local_4 - 1) * 0xae) = (char)_f.local_10;
                    *(char *)(DAT_006adb22 + (_f.local_4 - 1) * 0xae) = DAT_00715090 - 3;
                }
                if (_f.local_14 != 0) {
                    *(char *)(DAT_006adb21 + (_f.local_14 - 1) * 0xae) = *(char *)DAT_0069c99c;
                    *(char *)(DAT_006adb22 + (_f.local_14 - 1) * 0xae) = *(char *)DAT_0069c998;
                }
                FUN_00445cf0(_f.local_10, _f.local_10, DAT_00715090 - 3, 0xb, 0, 1);
                FUN_00445cf0(*(int *)DAT_0069c99c, *(int *)DAT_0069c99c, *(int *)DAT_0069c998, 0xb, 0, 1);
                FUN_00450160(2, 1);
                FUN_00445c10(1);
            }
        }
        return;
    }
}
