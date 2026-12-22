// MATCH: exact
// Oracle function at virtual address 0x0044a6e0.

extern int DAT_00690a00;
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_00697444;
extern int DAT_0069c8bc;
extern int DAT_0069c8f8;
extern char DAT_0069c93e;
extern unsigned char DAT_0069c948;
extern unsigned char DAT_0069c990;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern char DAT_00716fc0[];
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_004074b0();
extern int FUN_0044a590();
extern int FUN_0044ac00();
extern int FUN_0044ac50();

void FUN_0044a6e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_0069c93e;
    if (DAT_006e8ef0 == 0xa) {
        _f.local_8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    if (_f.local_8 > 0x14) {
        if (DAT_006e8ef0 == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        switch (_f.local_c) {
        case 0x15:
            if (DAT_0069c93e == -1) {
                DAT_0069c93e = *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1;
            }
            else {
                if (DAT_0069c93e > 0) {
                    DAT_0069c93e--;
                }
            }
            break;
        case 0x16:
            if (DAT_0069c93e == -1) {
                DAT_0069c93e = 0;
            }
            else {
                if (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 > DAT_0069c93e) {
                    DAT_0069c93e++;
                }
            }
            break;
        case 0x18:
            DAT_0069c93e = 0xff;
        case 0x17:
            FUN_00406e20(0);
            FUN_0044ac50(DAT_00697444, 2);
            (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
            return;
        }
        DAT_0069c8f8 = 1;
        if (DAT_0069c93e != _f.local_4) {
            DAT_0069c93e = (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 < DAT_0069c93e ? *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 : DAT_0069c93e) > -1 ? (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 < DAT_0069c93e ? *(unsigned char *)(DAT_00716fc0 + DAT_0069c990) - 1 : DAT_0069c93e) : -1;
            if (_f.local_4 != -1) {
                FUN_0044a590(_f.local_4, 1);
            }
            if (DAT_0069c93e != -1) {
                FUN_0044a590(DAT_0069c93e, 1);
            }
        }
    }
    else {
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 1 : DAT_006973c0 == 1) {
            DAT_00715090 = FUN_004074b0();
            if (*(unsigned char *)(DAT_00716fc0 + DAT_0069c990) > DAT_00715090) {
                if (DAT_006e8ef0 == 0xa) {
                    DAT_0069c93e = *(char *)(DAT_006e574c + (DAT_00715090 << 6));
                }
                else {
                    DAT_0069c93e = *(char *)(DAT_00692f9c + (DAT_00717610 << 6));
                }
                DAT_0069c948 = 1;
            }
            else {
                DAT_0069c93e = 0xff;
                DAT_0069c948 = 1;
            }
            if (DAT_006e8ef0 == 0xa ? DAT_0071508c & 4 : DAT_00690a00 & 4) {
                DAT_0069c8f8 = 1;
            }
        }
        else {
            if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 3 : DAT_006973c0 == 3) {
                DAT_0069c93e = 0xff;
            }
        }
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 5 : DAT_006973c0 == 5) {
            DAT_0069c8f8 = 1;
            if (DAT_0069c93e == -1) {
                FUN_0044ac00();
                (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
                return;
            }
        }
        if (_f.local_4 != -1) {
            FUN_0044a590(_f.local_4, 1);
        }
        if (DAT_0069c93e != -1) {
            FUN_0044a590(DAT_0069c93e, 1);
        }
        if ((DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) && DAT_0069c948 == 1 && DAT_0069c8f8 != 0) {
            FUN_0044ac00();
            (*(int (*)(char, char))DAT_0069c8bc)(DAT_0069c93e, (char)DAT_0069c990);
        }
    }
}
