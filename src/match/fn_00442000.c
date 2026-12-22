// MATCH: exact
// Oracle function at virtual address 0x00442000.

extern char DAT_0069c8c8[];
extern int DAT_0069c994;
extern char DAT_0069eb35[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_00441e90();
extern int FUN_00443f30();
extern int FUN_0044d760();
extern int FUN_00452350();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00442000(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = *(unsigned char *)(DAT_0069eb35 + DAT_0069c994 * 0xe78);
    switch (DAT_00715090) {
    case 0:
        if (FUN_00452350(*(int *)DAT_0069c8c8) >= 5 && _f.local_4 != *(int *)DAT_0069c8c8) {
            LoadStringA(DAT_006f7348, 0x1217, (int)DAT_006e8a00, 0xff);
            _f.local_10 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1216, (int)DAT_006dace0, 0xff);
            _f.local_14 = (int)DAT_006dace0;
            if (FUN_0044d760(DAT_006e932c, _f.local_14, _f.local_10, 0x34) == 6) {
                *(int *)DAT_0069c8c8 = *(unsigned char *)(DAT_0069eb35 + DAT_0069c994 * 0xe78);
                FUN_00406770(0);
                return;
            }
        }
        else {
            _f.local_c = -1;
            if (_f.local_4 != *(int *)DAT_0069c8c8) {
                *(char *)(DAT_0069eb35 + DAT_0069c994 * 0xe78) = *(char *)DAT_0069c8c8;
            }
        }
    case 1:
        FUN_00406e20(4);
        FUN_00443f30();
        return;
    default:
        _f.local_8 = *(int *)DAT_0069c8c8;
        *(int *)DAT_0069c8c8 = DAT_00715090 - 2;
        if (_f.local_8 != *(int *)DAT_0069c8c8) {
            FUN_00441e90(_f.local_8, 1);
            FUN_00441e90(*(int *)DAT_0069c8c8, 1);
        }
        return;
    }
}
