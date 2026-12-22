// MATCH: exact
// Oracle function at virtual address 0x0047cfa0.

extern int DAT_0058ac00;
extern int DAT_0058ac04;
extern int DAT_0058ac08;
extern int DAT_0067dc3c;
extern int DAT_00690a00;
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_0069c99c;
extern char DAT_0069ee10[];
extern char DAT_006b3d28;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00717610;
extern char DAT_00718240[];
extern int FUN_00407920();
extern int FUN_00409dc0();
extern int FUN_0040b0a0();
extern int FUN_0044d760();
extern int FUN_0044fce0();
extern int FUN_00450ad0();
extern int FUN_0047c780();
extern int FUN_0047c8c0();
extern int FUN_0047cad0();
extern int FUN_0047ccf0();
extern int FUN_0047d350();
extern int FUN_0047d490();
extern int FUN_0047da40(int, int, int, char);
extern int FUN_0047e7d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseCapture(void);

void FUN_0047cfa0(void)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_00407920();
        if (DAT_0067dc3c == 1) {
            FUN_0047e7d0();
        }
        else {
            FUN_0040b0a0();
        }
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_10 >= 0x64) {
            FUN_00450ad0();
            return;
        }
        DAT_006dd4f8 = 0xb;
        if (DAT_006e8ef0 == 0xa) {
            if (DAT_00715094 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        else {
            if (DAT_006973c0 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        if (_f.local_14 != 0) {
        }
        else {
            if (DAT_006e8ef0 == 0xa) {
                if (DAT_00715094 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            else {
                if (DAT_006973c0 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            if (_f.local_18 != 0) {
                _f.local_4 = DAT_0069c99c;
                if (DAT_006e8ef0 == 0xa) {
                    DAT_0069c99c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
                }
                else {
                    DAT_0069c99c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
                }
                FUN_0047ccf0(_f.local_4, 0, 1);
                FUN_0047ccf0(DAT_0069c99c, 1, 1);
            }
            else {
                if (DAT_006e8ef0 == 0xa) {
                    _f.local_1c = DAT_0071508c & 1;
                }
                else {
                    _f.local_1c = DAT_00690a00 & 1;
                }
                if (_f.local_1c != 0) {
                    DAT_00690a00 &= -2;
                    DAT_0058ac04 = DAT_00690a00;
                    DAT_00690a00 &= -5;
                    DAT_0058ac04 = DAT_00690a00;
                    ReleaseCapture();
                    if (*(unsigned char *)(DAT_0069ee10 + DAT_0069c99c + DAT_006dc7e0 * 0xe78) != 0xff) {
                        FUN_0047d490(1);
                        LoadStringA(DAT_006f7348, 0x18c8, (int)DAT_006e8a00, 0xff);
                        _f.local_20 = (int)DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x18c7, (int)DAT_006dace0, 0xff);
                        _f.local_24 = (int)DAT_006dace0;
                        FUN_0044d760(DAT_006e932c, _f.local_24, _f.local_20, 0);
                    }
                    else {
                        _f.local_c = *(char *)(DAT_00718240 + DAT_0069c99c);
                        _f.local_8 = FUN_0047d350(DAT_006dc7e0, DAT_0069c99c, (unsigned char)_f.local_c);
                        if (FUN_0047da40(DAT_006dc7e0, DAT_0069c99c, _f.local_8, _f.local_c) != 0) {
                            DAT_006b3d28 = 1;
                            FUN_0047ccf0(DAT_0069c99c, 1, 1);
                            FUN_0047c780();
                            FUN_0047c8c0(1);
                            FUN_0047cad0(1);
                        }
                    }
                    DAT_00717610 = FUN_0044fce0();
                    DAT_0058ac00 = DAT_00717610;
                    if (DAT_00717610 != 0x270f) {
                        DAT_006973c0 = 1;
                        DAT_0058ac08 = DAT_006973c0;
                        FUN_0047cfa0();
                    }
                }
            }
        }
        return;
    }
}
