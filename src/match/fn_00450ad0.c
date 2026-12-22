// MATCH: exact
// Oracle function at virtual address 0x00450ad0.

extern char DAT_006909f8[];
extern int DAT_00690a00;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f9c[];
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern int DAT_006973c0;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7350;
extern int DAT_0071508c;
extern int DAT_00715094;
extern char DAT_00717610[];
extern int DAT_00717614;
extern unsigned char DAT_0071761c;
extern char DAT_00717620;
extern int FUN_004091c0();
extern int FUN_0044d6a0();
extern int FUN_00451200();
extern int FUN_00451550();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_00450ad0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (*(int *)(DAT_00692f9c + (*(int *)DAT_00717610 << 6)) > 0xc8) {
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) {
            if ((DAT_00695ef4 + 0) == DAT_00695f0c && DAT_00695ef4 != -1) {
                _f.local_4 = 1;
            }
            else {
                _f.local_4 = 0;
            }
            FUN_00451550();
            if (DAT_00695ef4 != -1) {
                FUN_004091c0(*(int *)(DAT_00692f90 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14, DAT_006f7350);
                FUN_0044d6a0(*(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14);
            }
            if (_f.local_4 != 0) {
                *(int *)DAT_006909f8 = DAT_00695ef4 + 1;
                if (*(int *)DAT_006909f8 >= 0 && *(int *)DAT_006909f8 <= 0x30) {
                    if (*(int *)DAT_006909f8 == 0x2a) {
                        *(int *)DAT_006909f8 = DAT_0071761c;
                        DAT_0071761c = DAT_00717620;
                        DAT_00717620 = *(char *)DAT_006909f8;
                    }
                    else {
                        DAT_0071761c = DAT_00717620;
                        DAT_00717620 = *(char *)DAT_006909f8;
                    }
                    FUN_00451200(*(int *)DAT_006909f8);
                }
                DAT_00695ef4 = -1;
                return;
            }
            else {
                DAT_00695ef4 = -1;
            }
        }
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 1 : DAT_006973c0 == 1) {
            _f.local_8 = *(int *)DAT_00717610;
            FUN_00451550();
            *(int *)DAT_00717610 = _f.local_8;
            SetTimer(DAT_006e932c, 0xc, 0x1f4, 0);
            DAT_00695f0c = *(int *)(DAT_00692f9c + (*(int *)DAT_00717610 << 6)) - 0xc9;
            DAT_00692f64 = *(int *)(DAT_00692f74 + (*(int *)DAT_00717610 << 6));
            DAT_00692f68 = *(int *)(DAT_00692f78 + (*(int *)DAT_00717610 << 6));
            DAT_00717614 = 1;
        }
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 5 : DAT_006973c0 == 5) {
            DAT_00695ef4 = *(int *)(DAT_00692f9c + (*(int *)DAT_00717610 << 6)) - 0xc9;
            DAT_00695f0c = DAT_00695ef4;
            *(int *)DAT_006909f8 = *(int *)DAT_00717610;
            DAT_00692f64 = *(int *)(DAT_00692f74 + (*(int *)DAT_00717610 << 6));
            DAT_00692f68 = *(int *)(DAT_00692f78 + (*(int *)DAT_00717610 << 6));
            DAT_00717614 = 1;
        }
        if (((DAT_006e8ef0 == 0xa ? DAT_0071508c & 4 : DAT_00690a00 & 4) || (DAT_006e8ef0 == 0xa ? DAT_00715094 == 5 : DAT_006973c0 == 5)) && DAT_00695ef4 != -1 && (DAT_00695ef4 + 0) == DAT_00695f0c && !(DAT_006e8ef0 == 0xa ? DAT_00715094 == 3 : DAT_006973c0 == 3)) {
            FUN_004091c0(*(int *)(DAT_00692f94 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14, DAT_006f7350);
            FUN_0044d6a0(*(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14);
        }
        if (DAT_006e8ef0 == 0xa ? DAT_00715094 == 3 : DAT_006973c0 == 3) {
            FUN_00451550();
            if (DAT_00695ef4 != -1 && (DAT_00695ef4 + 0) == DAT_00695f0c) {
                FUN_004091c0(*(int *)(DAT_00692f90 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14, DAT_006f7350);
                FUN_0044d6a0(*(int *)(DAT_00692f74 + (*(int *)DAT_006909f8 << 6)), *(int *)(DAT_00692f78 + (*(int *)DAT_006909f8 << 6)), 0x14, 0x14);
            }
        }
    }
    else {
        if (*(int *)(DAT_00692f9c + (*(int *)DAT_00717610 << 6)) > 0x64) {
            *(int *)DAT_00717610 = *(int *)(DAT_00692f9c + (*(int *)DAT_00717610 << 6)) - 0x64;
            if (*(int *)DAT_00717610 >= 0 && *(int *)DAT_00717610 <= 0x30) {
                if (*(int *)DAT_00717610 == 0x2a) {
                    *(int *)DAT_00717610 = DAT_0071761c;
                    DAT_0071761c = DAT_00717620;
                    DAT_00717620 = *(char *)DAT_00717610;
                }
                else {
                    DAT_0071761c = DAT_00717620;
                    DAT_00717620 = *(char *)DAT_00717610;
                }
                FUN_00451200(*(int *)DAT_00717610);
            }
        }
    }
}
