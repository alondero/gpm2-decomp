// MATCH: exact
// Oracle function at virtual address 0x00487f10.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern char DAT_00638bb0[];
extern unsigned char DAT_00651240;
extern char DAT_006515fa[];
extern char DAT_00661137;
extern unsigned char DAT_0066d188;
extern short DAT_0066d252;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern char DAT_0069eb3b[];
extern int FUN_004870a0();
extern int FUN_00514530();
extern int FUN_0051f690();
extern int FUN_00520720();
extern int rand();

void FUN_00487f10(void)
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

    _f.local_18 = 0;
    _f.local_c = 0;
    _f.local_10 = 0;
    for (_f.local_18 = 0; _f.local_18 < 0xd; _f.local_18++) {
        *(char *)(DAT_006515fa + _f.local_18 * 0x62) = 0;
    }
    DAT_0066d252 = DAT_0066d188;
    for (_f.local_4 = 0; _f.local_4 < 0x1a; _f.local_4++) {
        for (_f.local_18 = 0; _f.local_18 < 0x27; _f.local_18++) {
            if (*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x502) == _f.local_4 && *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                break;
            }
        }
        if (_f.local_18 < 0x27) {
            if (*(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x514) != 5 && *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x514) < 8) {
            }
            (*(char *)(DAT_006515fa + *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24) * 0x62))++;
            _f.local_10++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x68) = 0;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 4) = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8) = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 2) = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0xa) = *(short *)(DAT_00638bb0 + _f.local_c * 2) * 2;
            _f.local_c++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x66) = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x62) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x66);
            _f.local_c++;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x28) = 0;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x1a) = 0;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x1c) = DAT_0066d252;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x1e) = DAT_0066d252;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0xc) = _f.local_4;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e8) = 0;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e6) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e8);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e4) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e6);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e2) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4e4);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f0) = 0;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4ee) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f0);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4ec) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4ee);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4ea) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4ec);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f8) = 0x270f;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f6) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f8);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f4) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f6);
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f2) = *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x4f4);
            if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) != 1) {
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x7e) = 0x14;
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x510) = 0;
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x511) = 0;
                *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x80) = 0;
                *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x512) = 0;
            }
            if (DAT_00661137 == 0) {
                if (*(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x7e) < 0xa) {
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x7e) = 0x14;
                }
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x510) = 0;
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x511) = 0;
                *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x80) = 0;
                *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x512) = 0;
            }
            if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) != 1) {
                FUN_004870a0(_f.local_18);
                _f.local_14 = DAT_0066d188;
            }
            if (DAT_00661137 == 0 || DAT_00651240 == 1) {
                for (_f.local_8 = 0; _f.local_8 < 4; _f.local_8++) {
                    ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_8] = 0xff;
                }
                _f.local_14 = DAT_0066d188;
                if (rand() * 3 / 0x7fff == 0 && _f.local_14 > 0x32) {
                    _f.local_14 = _f.local_14 / 4;
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5e) = _f.local_14 - rand() * 3 / 0x7fff;
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5f) = _f.local_14 * 2 - rand() * 3 / 0x7fff;
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x60) = _f.local_14 * 3 - rand() * 3 / 0x7fff;
                }
                else {
                    _f.local_14 = _f.local_14 / 3;
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5e) = (char)_f.local_14;
                    *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5f) = _f.local_14 * 2 - rand() * 3 / 0x7fff;
                }
                if (*(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x26) == 1) {
                    for (_f.local_14 = 0; _f.local_14 < 4; _f.local_14++) {
                        if (((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] != 0xff) {
                            ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] = ((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] - 3;
                        }
                    }
                }
                *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x7e) = FUN_00514530(_f.local_18);
            }
        }
    }
    if (DAT_0057b2ee != 0) {
    }
    DAT_0066d26a = 0x27;
    if (DAT_0066dc37 == 5) {
        FUN_0051f690();
        FUN_00520720();
    }
    DAT_00661137 = 1;
}
