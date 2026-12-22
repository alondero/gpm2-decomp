// MATCH: exact
// Oracle function at virtual address 0x0043da90.

extern int DAT_0069c994;
extern char DAT_0069eb32[];
extern int DAT_006be744;
extern char DAT_006dace0[];
extern int DAT_006e8eec;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int FUN_00406de0();
extern int FUN_004091c0();
extern int FUN_00411340();
extern int FUN_0043dc10();
extern int FUN_0044ad40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0043da90(void)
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

    _f.local_10 = 0;
    _f.local_14 = 0;
    _f.local_18 = -1;
    _f.local_8 = DAT_006e8eec + 0x19;
    _f.local_4 = DAT_006be744 + 0x37;
    FUN_00411340(0);
    FUN_0044ad40(2, 6, 1);
    LoadStringA(DAT_006f7348, 0x118b, (int)DAT_006dace0, 0xff);
    _f.local_1c = (int)DAT_006dace0;
    FUN_00406de0(_f.local_1c, 0x14, 0x23, 0, 0xdc);
    for (; _f.local_14 < 5; _f.local_14++) {
        for (_f.local_10 = 0; _f.local_10 < 8; _f.local_10++) {
            _f.local_18++;
            FUN_004091c0(_f.local_18, _f.local_10 * 0x26 + _f.local_8, _f.local_14 * 0x26 + _f.local_4, 0x20, 0x20, DAT_006f7344);
        }
    }
    _f.local_c = *(unsigned char *)(DAT_0069eb32 + DAT_0069c994 * 0xe78);
    _f.local_10 = _f.local_c % 8 * 0x26 + _f.local_8;
    _f.local_14 = _f.local_c / 8 * 0x26 + _f.local_4;
    FUN_0043dc10(_f.local_10 - 2, _f.local_14 - 2, 0x24, 0x24, 0xb);
}
