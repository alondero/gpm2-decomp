// MATCH: exact
// Oracle function at virtual address 0x00408c30.

extern int DAT_006be740;
extern char DAT_006becd0[];
extern char DAT_006cccd0[];
extern int DAT_006dd4f4;
extern int DAT_006dfb08;
extern int DAT_006e5714;
extern int DAT_006e5718;
extern char DAT_006e9340[];
extern int DAT_006f7360;
extern int DAT_006f7364;
extern int DAT_006f7368;
extern int DAT_006f736c;
extern char DAT_006f7cf0[];
extern char DAT_00705cf0[];
extern int DAT_00713cf0;
extern int FUN_00408ea0();

void FUN_00408c30(char param_1, char param_2, int param_3, int param_4)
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

    _f.local_8 = DAT_006dd4f4;
    _f.local_c = (int)DAT_006e9340;
    switch (param_2) {
    case 2:
        _f.local_c = (int)DAT_006cccd0;
        break;
    case 3:
        _f.local_c = DAT_00713cf0;
        break;
    case 4:
        _f.local_c = DAT_006be740;
        break;
    case 5:
        _f.local_c = (int)DAT_006becd0;
        break;
    case 7:
        _f.local_c = (int)DAT_006f7cf0;
        break;
    case 8:
        _f.local_c = (int)DAT_00705cf0;
        break;
    case 9:
        if (DAT_006dfb08 >= 0x9f) {
            DAT_006dfb08 -= 0x9f;
            _f.local_c = DAT_006f7368;
        }
        else {
            _f.local_c = DAT_006f7360;
        }
        if (DAT_006dfb08 > 0x5a) {
            return;
        }
        break;
    case 0xa:
        if (DAT_006dfb08 >= 0x9f) {
            DAT_006dfb08 -= 0x9f;
            _f.local_c = DAT_006f736c;
        }
        else {
            _f.local_c = DAT_006f7364;
        }
        if (DAT_006dfb08 > 0x5a) {
            return;
        }
        break;
    }
    if (DAT_006e5714 < 0) {
    }
    else {
        if (DAT_006e5718 < 0) {
        }
        else {
            if (((&param_4)[0] + 0) + DAT_006e5718 > 0x1cb) {
            }
            else {
                if (((&param_3)[0] + 0) + DAT_006e5714 > 0x27f) {
                    FUN_00408ea0(_f.local_c, (unsigned char)param_1, param_3, param_4);
                }
                else {
                    _f.local_c += (int)((unsigned int)param_4 * param_3) * DAT_006dfb08;
                    _f.local_8 += DAT_006e5718 * 0x280 + DAT_006e5714;
                    _f.local_4 = _f.local_8;
                    for (_f.local_14 = 0; ((&param_4)[0] + 0) > _f.local_14; _f.local_14++) {
                        for (_f.local_10 = 0; ((&param_3)[0] + 0) > _f.local_10; _f.local_10++) {
                            if (*(unsigned char *)(_f.local_c) == 0xf) {
                                *(char *)(_f.local_8) = param_1;
                            }
                            else {
                                if (*(unsigned char *)(_f.local_c) != 0) {
                                    *(char *)(_f.local_8) = *(char *)(_f.local_c);
                                }
                            }
                            _f.local_c++;
                            _f.local_8++;
                        }
                        _f.local_8 -= param_3;
                        _f.local_8 += 0x280;
                    }
                }
            }
        }
    }
}
