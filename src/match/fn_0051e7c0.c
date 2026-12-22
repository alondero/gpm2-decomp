// MATCH: exact
// Oracle function at virtual address 0x0051e7c0.

extern int DAT_0054e130;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern char DAT_006adb20[];
extern char DAT_006adb2c[];
extern char DAT_006adb34[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int FUN_00406770();
extern int FUN_00406830();
extern int FUN_00406e20();
extern int FUN_0044d760();
extern int FUN_00472f60();
extern int FUN_00482840();
extern int FUN_004875a0();
extern int FUN_004875c0();
extern int FUN_00487760();
extern int FUN_004b4010();
extern int FUN_004f50e0();
extern int FUN_00511840();
extern int FUN_00511b00();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int FUN_0052c5d0();
extern int FUN_00532960();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();

void FUN_0051e7c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_00715090;
    FUN_004f50e0(0);
    switch (_f.local_4) {
    case 0:
        FUN_00406e20(0);
        FUN_005270a0();
        FUN_00523390();
        if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x16) != DAT_0054e130) {
            switch (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x16)) {
            case 5:
                FUN_00511840(0, 2);
                FUN_00511840(1, 2);
                FUN_00511840(2, 2);
                if (rand() * 0x64 / 0x7fff == 0) {
                    FUN_004b4010(0x3d, 0, 6, *(char *)(DAT_006adb20 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
                }
                break;
            case 8:
                FUN_00511840(0, 0x17);
                FUN_00511840(1, 0x17);
                FUN_00511840(2, 0x17);
                if (rand() * 0x64 / 0x7fff == 0) {
                    FUN_004b4010(0x3d, 0, 9, *(char *)(DAT_006adb20 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
                }
                break;
            case 7:
                _f.local_8 = *(char *)(DAT_006adb34 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae) < *(char *)(DAT_006adb2c + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae) ? *(char *)(DAT_006adb34 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae) : *(char *)(DAT_006adb2c + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae);
                _f.local_8 = _f.local_8 * 3;
                _f.local_8 += 0x17;
                FUN_00511840(0, _f.local_8);
                FUN_00511840(1, _f.local_8);
                FUN_00511840(2, _f.local_8);
                if (rand() * 0x64 / 0x7fff == 0) {
                    FUN_004b4010(0x3d, 0, 9, *(char *)(DAT_006adb20 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
                }
                break;
            default:
                break;
            }
        }
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            FUN_00532960(0, DAT_00645d00, 4, *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x16), 0);
        }
        if (DAT_00645d02 != 5) {
            if (DAT_0067db2b == 1) {
                FUN_004875a0();
            }
            switch (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x16)) {
            case 5:
            case 7:
            case 8:
                if (DAT_0067d9d6 != 0) {
                    FUN_0052c5d0(1, 1);
                    FUN_004875c0();
                }
                else {
                    FUN_00482840(1, 1);
                }
                break;
            }
        }
        return;
    case 1:
        FUN_00472f60(DAT_00715090, 1);
        *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x74) = *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x74) ^ 0x200;
        FUN_00406830(DAT_00715090, 0);
        return;
    case 0xb:
        FUN_00487760();
        LoadStringA(DAT_006f7348, 0x1bfb, (int)DAT_006e8a00, 0xff);
        _f.local_c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x2304, (int)DAT_006dace0, 0xff);
        _f.local_10 = (int)DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, _f.local_10, _f.local_c, 0x34) == 6) {
            *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) = 2;
            FUN_00511b00(7);
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                FUN_00532960(0, DAT_00645d00, 5, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78), 0);
            }
        }
        return;
    default:
        *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x16) = DAT_00715090 - 2;
        FUN_00406770(0);
        return;
    }
}
