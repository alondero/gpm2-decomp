// MATCH: exact
// Oracle function at virtual address 0x004b20e0.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069f136[];
extern char DAT_0069f4ec[];
extern char DAT_0069f556[];
extern char DAT_0069f5d6[];
extern int DAT_006abbc6;
extern int DAT_006abf7c;
extern int DAT_006abfe6;
extern int DAT_006ac066;
extern char DAT_006b4780[];
extern char DAT_006b47f4[];
extern char DAT_006b603c[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
struct block_144 { char bytes[144]; };
extern int FUN_0044d760();
extern int FUN_00459eb0();
extern int FUN_0046ee00();
extern int FUN_004b24d0();
extern int FUN_004c1760();
extern int FUN_004c17b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);

int FUN_004b20e0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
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
    _f.local_8 = 0;
    _f.local_18 = (int)(DAT_006b4780 + 0x17a0);
    _lread(param_1, _f.local_18, 0x90);
    *(struct block_144 *)(DAT_006b603c + 4) = *(struct block_144 *)(DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90);
    _f.local_c = (int)(DAT_006b4780 + 0x18c0);
    DAT_006abf7c = *(int *)(DAT_0069f4ec + DAT_0069c994 * 0xe78);
    DAT_006abfe6 = *(int *)(DAT_0069f556 + DAT_0069c994 * 0xe78);
    DAT_006ac066 = *(int *)(DAT_0069f5d6 + DAT_0069c994 * 0xe78);
    DAT_006abbc6 = *(int *)(DAT_0069f136 + DAT_0069c994 * 0xe78);
    _f.local_4 = FUN_004b24d0(_f.local_18, _f.local_c);
    if (FUN_004c1760(DAT_0069c994, _f.local_4) == 0) {
        LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
        _f.local_1c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b87, (int)DAT_006dace0, 0xff);
        _f.local_20 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_20, _f.local_1c, 0);
    }
    else {
        FUN_004c17b0(DAT_0069c994, _f.local_4);
        *(int *)(DAT_0069f136 + DAT_0069c994 * 0xe78) = DAT_006abbc6;
        *(int *)(DAT_0069f4ec + DAT_0069c994 * 0xe78) = DAT_006abf7c;
        *(int *)(DAT_0069f556 + DAT_0069c994 * 0xe78) = DAT_006abfe6;
        *(int *)(DAT_0069f5d6 + DAT_0069c994 * 0xe78) = DAT_006ac066;
        *(short *)(_f.local_c + 0x2a) = *(short *)(_f.local_18 + 0x2a);
        *(short *)(_f.local_c + 0x16) = *(short *)(_f.local_18 + 0x16);
        *(short *)(_f.local_c + 0x18) = *(short *)(_f.local_18 + 0x18);
        *(short *)(_f.local_c + 0x1a) = *(short *)(_f.local_18 + 0x1a);
        *(short *)(_f.local_c + 0x2c) = *(short *)(_f.local_18 + 0x2c);
        for (_f.local_14 = 0; _f.local_14 < 7; _f.local_14++) {
            *(short *)(_f.local_c + _f.local_14 * 2 + 0x1c) = *(short *)(_f.local_18 + _f.local_14 * 2 + 0x1c);
        }
        for (_f.local_14 = 0; _f.local_14 < 4; _f.local_14++) {
            *(char *)(_f.local_14 + _f.local_c + 0x89) = *(char *)(_f.local_14 + _f.local_18 + 0x89);
        }
        *(short *)(_f.local_c + 0x72) = *(short *)(_f.local_18 + 0x72);
        *(short *)(_f.local_c + 0x76) = *(short *)(_f.local_18 + 0x76);
        *(short *)(_f.local_c + 0x74) = FUN_00459eb0(DAT_0069c994, DAT_0069c998);
        *(struct block_144 *)(DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = *(struct block_144 *)(DAT_006b603c + 4);
        *(short *)(DAT_006b47f4 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = FUN_00459eb0(DAT_0069c994, DAT_0069c998);
        FUN_0046ee00(DAT_006dc7e0, DAT_0069c998);
        LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
        _f.local_24 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b96, (int)DAT_006dace0, 0xff);
        _f.local_28 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_28, _f.local_24, 0);
    }
    return 1;
}
