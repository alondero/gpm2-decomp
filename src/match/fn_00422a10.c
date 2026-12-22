// MATCH: exact
// Oracle function at virtual address 0x00422a10.

#include "staff.h"

extern char DAT_0058abc0[];
extern short DAT_00645d02;
extern char DAT_00690a10[];
extern int DAT_0069c994;
extern int DAT_006b7420;
extern int DAT_006b7578;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715ebc[];
extern char DAT_00715ec0[];
extern char DAT_00715ec4[];
extern char DAT_00715ec8[];
extern char DAT_00715ecc[];
extern char DAT_00715ed0[];
extern char DAT_00715ed4[];
extern char DAT_00715ed8[];
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0041b090();
extern int FUN_00423180();
extern int FUN_00424d80();
extern int FUN_00425900();
extern int FUN_004281c0();
extern int FUN_0044d760();
extern int FUN_0044eb90();
extern int FUN_0046f7d0();
extern int FUN_004cf8e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();
extern int strcpy();

void FUN_00422a10(void)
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

    switch (DAT_00717610) {
    case -1:
        if (DAT_006e9328 == 7) {
            FUN_0046f7d0(2, 4);
        }
        else {
            FUN_0046f7d0(2, 5);
        }
        return;
    case 0:
        if (DAT_00645d02 == 0xa) {
        }
        else {
            FUN_00409dc0(0);
        }
        return;
    case 1:
        if (DAT_00645d02 == 0xa) {
            FUN_004cf8e0();
        }
        else {
            FUN_0041b090();
        }
        return;
    case 2:
        _f.local_4 = 0;
        switch (DAT_006e9328) {
        case 4:
            if (((&designers[DAT_0069c994].assistant_salary[4])[0] + 0) > atol((int)(DAT_00690a10 + 0x64))) {
                _f.local_4 = 1;
            }
            break;
        case 5:
            if (((&engineers[DAT_0069c994].assistant_salary[4])[0] + 0) > atol((int)(DAT_00690a10 + 0x64))) {
                _f.local_4 = 1;
            }
            break;
        case 6:
            if ((mechanics[DAT_0069c994].assistant_salary[4] + 0) > atol((int)(DAT_00690a10 + 0x64))) {
                _f.local_4 = 1;
            }
            break;
        case 7:
            if (((&commercial_managers[DAT_0069c994].assistant_salary[4])[0] + 0) > atol((int)(DAT_00690a10 + 0x64))) {
                _f.local_4 = 1;
            }
            break;
        }
        if (_f.local_4 != 0) {
            switch (DAT_006e9328) {
            case 4:
                sprintf((int)(DAT_00690a10 + 0x64), (int)DAT_00715ebc, designers[DAT_0069c994].assistant_salary[4]);
                break;
            case 5:
                sprintf((int)(DAT_00690a10 + 0x64), (int)DAT_00715ec0, engineers[DAT_0069c994].assistant_salary[4]);
                break;
            case 6:
                sprintf((int)(DAT_00690a10 + 0x64), (int)DAT_00715ec4, mechanics[DAT_0069c994].assistant_salary[4]);
                break;
            case 7:
                sprintf((int)(DAT_00690a10 + 0x64), (int)DAT_00715ec8, commercial_managers[DAT_0069c994].assistant_salary[4]);
                break;
            }
            strcpy((int)(DAT_0058abc0 + 0x3072), (int)(DAT_00690a10 + 0x64));
            FUN_0044eb90(2, 0);
            if (DAT_006e9328 == 7) {
                LoadStringA(DAT_006f7348, 0x12c, (int)DAT_006e8a00, 0xff);
                _f.local_8 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1fee, (int)DAT_006dace0, 0xff);
                _f.local_c = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_c, _f.local_8, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x12c, (int)DAT_006e8a00, 0xff);
                _f.local_10 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1fed, (int)DAT_006dace0, 0xff);
                _f.local_14 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_14, _f.local_10, 0);
            }
        }
        return;
    case 3:
        if (atol((int)(DAT_00690a10 + 0x96)) <= 0) {
            switch (DAT_006e9328) {
            case 4:
                sprintf((int)(DAT_00690a10 + 0x96), (int)DAT_00715ecc, designers[DAT_0069c994].contract_length);
                break;
            case 5:
                sprintf((int)(DAT_00690a10 + 0x96), (int)DAT_00715ed0, engineers[DAT_0069c994].contract_length);
                break;
            case 6:
                sprintf((int)(DAT_00690a10 + 0x96), (int)DAT_00715ed4, mechanics[DAT_0069c994].contract_length);
                break;
            case 7:
                sprintf((int)(DAT_00690a10 + 0x96), (int)DAT_00715ed8, commercial_managers[DAT_0069c994].contract_length);
                break;
            }
            FUN_0044eb90(3, 0);
            strcpy((int)(DAT_0058abc0 + 0x30a4), (int)(DAT_00690a10 + 0x96));
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
            _f.local_18 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1ff3, (int)DAT_006dace0, 0xff);
            _f.local_1c = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_1c, _f.local_18, 0);
        }
        return;
    case 6:
        _f.local_4 = FUN_00423180(DAT_006dc7e0, DAT_006e9328, DAT_0069c994, atol((int)(DAT_00690a10 + 0x64)), atol((int)(DAT_00690a10 + 0x96)), atol((int)(DAT_00690a10 + 0xc8)), atol((int)(DAT_00690a10 + 0xfa)));
        if (_f.local_4 != 0) {
            FUN_00424d80(_f.local_4, atol((int)(DAT_00690a10 + 0x64)), atol((int)(DAT_00690a10 + 0x96)), atol((int)(DAT_00690a10 + 0xc8)), atol((int)(DAT_00690a10 + 0xfa)));
            if (_f.local_4 == 0x48) {
                DAT_006b7420 = DAT_006e9328;
                switch (DAT_006e9328) {
                case 4:
                    DAT_006b7578 = (char)designers[DAT_0069c994].team;
                    break;
                case 5:
                    DAT_006b7578 = (char)engineers[DAT_0069c994].team;
                    break;
                case 6:
                    DAT_006b7578 = (char)mechanics[DAT_0069c994].team;
                    break;
                case 7:
                    DAT_006b7578 = (char)commercial_managers[DAT_0069c994].team;
                    break;
                }
                FUN_00425900(_f.local_4);
            }
        }
        else {
            FUN_004281c0();
        }
        return;
    }
}
