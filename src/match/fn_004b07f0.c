// MATCH: exact
// Oracle function at virtual address 0x004b07f0.

extern char DAT_0061b262[];
extern char DAT_0061b26c[];
extern char DAT_0061b26e[];
extern char DAT_00638800[];
extern char DAT_00638810[];
extern char DAT_00638a32[];
extern char DAT_00638a33[];
extern char DAT_00638a40[];
extern char DAT_00638b80[];
extern char DAT_00638ba7[];
extern int DAT_00638ba8;
extern char DAT_00638bb0[];
extern char DAT_00638cf0[];
extern char DAT_00645d00[];
extern char DAT_00645d02[];
extern char DAT_00645dac[];
extern char DAT_00645db0[];
extern char DAT_00645dd8[];
extern char DAT_00645dda[];
extern char DAT_00645de0[];
extern char DAT_00645e10[];
extern char DAT_00645e40[];
extern char DAT_00645fc6[];
extern char DAT_00645fc8[];
extern char DAT_00645fca[];
extern char DAT_00646080[];
extern char DAT_00646670[];
extern char DAT_00647430[];
extern char DAT_00647457[];
extern char DAT_0064745a[];
extern char DAT_0064745c[];
extern char DAT_00647460[];
extern char DAT_006510d0[];
extern char DAT_006510d1[];
extern char DAT_006510d2[];
extern char DAT_00651110[];
extern char DAT_00651240[];
extern char DAT_00651250[];
extern char DAT_00651474[];
extern char DAT_006514ce[];
extern char DAT_006514d0[];
extern char DAT_006514e0[];
extern char DAT_00651596[];
extern char DAT_006515a0[];
extern char DAT_006515b0[];
extern char DAT_00651b0c[];
extern char DAT_00651b10[];
extern char DAT_00651b20[];
extern char DAT_00651b50[];
extern char DAT_00651b78[];
extern char DAT_006610f8[];
extern char DAT_00661100[];
extern char DAT_00661137[];
extern char DAT_00661208[];
extern char DAT_0066120a[];
extern char DAT_00662c78[];
extern char DAT_0066d1ac[];
extern char DAT_0066d200[];
extern char DAT_0066d24e[];
extern char DAT_0066d250[];
extern char DAT_0066d252[];
extern char DAT_0066d260[];
extern char DAT_0066d261[];
extern char DAT_0066d262[];
extern char DAT_0066d264[];
extern char DAT_0066d266[];
extern char DAT_0066d268[];
extern char DAT_0066d26a[];
extern char DAT_0066d26c[];
extern char DAT_0066d3b0[];
extern char DAT_0066d3b2[];
extern char DAT_0066d3b6[];
extern char DAT_0066d3bc[];
extern char DAT_0066d3c0[];
extern char DAT_0066d3cc[];
extern char DAT_0066d3d0[];
extern char DAT_0066d408[];
extern char DAT_0066d40c[];
extern char DAT_0066dc10[];
extern char DAT_0066dc40[];
extern char DAT_0066de70[];
extern char DAT_0066e507[];
extern char DAT_0066e508[];
extern char DAT_0066e510[];
extern int DAT_0066e53c;
extern char DAT_006789d0[];
extern char DAT_0067d82c[];
extern char DAT_0067d82e[];
extern char DAT_0067d840[];
extern char DAT_0067d9c6[];
extern char DAT_0067db00[];
extern char DAT_0067db2a[];
extern char DAT_0067db2b[];
extern char DAT_0067db2c[];
extern char DAT_0067dbd0[];
extern char DAT_0067dbd4[];
extern char DAT_0067dbe0[];
extern char DAT_00680f90[];
extern char DAT_006907e0[];
extern char DAT_0069cbb0[];
extern char DAT_0069cf30[];
extern char DAT_006b1ca0[];
extern char DAT_006b3380[];
extern char DAT_00718768[];
extern char DAT_0071876c[];
extern char DAT_00718778[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern int _msize();

int FUN_004b07f0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        short local_4;
        char pad_1[2];
    } _f;
#pragma pack(pop)

    _f.local_4 = 1;
    if (_lwrite(param_1, (int)&_f.local_4, 2) == -1) {
        return 0;
    }
    _f.local_4 = 0;
    if (_lwrite(param_1, (int)&_f.local_4, 2) == -1) {
        return 0;
    }
    *(short *)&_f.local_8 = _msize(DAT_0066e53c);
    if (_lwrite(param_1, (int)&_f.local_8, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, DAT_00638ba8, _f.local_8 & 0xffff) == -1) {
        return 0;
    }
    *(short *)&_f.local_8 = 0x55c;
    if (_lwrite(param_1, (int)&_f.local_8, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006515b0, _f.local_8 & 0xffff) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006907e0, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00680f90, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0064745c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3b6, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00661137, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651240, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645d00, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067db2c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638cf0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00718778, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00662c78, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651110, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066dc40, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651250, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638810, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00646670, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066dc10, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00647460, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645de0, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645fc6, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067dbd0, 4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066e508, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d200, 0x4e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00661137, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638a40, 0x138) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651b50, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067db2a, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645dda, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067d9c6, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d268, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00718768, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0071876c, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651474, 4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d264, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0064745c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d24e, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638a32, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006514e0, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067dbd0, 4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00661208, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00646080, 0x5e6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067dbd4, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00647430, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3b2, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645dd8, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006515a0, 0x10) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651b78, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d26c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d408, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067db2b, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d40c, 4) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0061b26c, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006510d1, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638a33, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d261, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006610f8, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638bb0, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651110, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651240, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00646670, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3cc, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d262, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006514ce, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d250, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3d0, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00647457, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d260, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067d82e, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645fca, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3bc, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3b6, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006510d0, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066de70, 0x28) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3c0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067d82c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066e507, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651596, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651b0c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006510d2, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0064745a, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066120a, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d266, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d1ac, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00661100, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d26a, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651b10, 0xe) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069cbb0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b1ca0, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006b3380, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0069cf30, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067d840, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645e40, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006789d0, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645db0, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645e10, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638b80, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00651b20, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066e510, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067db00, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067dbe0, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d252, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645d02, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_006514d0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645dac, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066d3b0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638800, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645fc8, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0066e508, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00662c78, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00645d00, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638cf0, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0067db2c, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_00638ba7, 1) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0061b26e, 2) == -1) {
        return 0;
    }
    if (_lwrite(param_1, (int)DAT_0061b262, 2) == -1) {
        return 0;
    }
    return 1;
}
