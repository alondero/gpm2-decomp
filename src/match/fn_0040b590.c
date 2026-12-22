// MATCH: exact
// Oracle function at virtual address 0x0040b590.

extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb37[];
extern char DAT_0069eb3b[];
extern char DAT_0069eb3c[];
extern char DAT_0069eb44[];
extern char DAT_0069eb48[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

char FUN_0040b590(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        char local_26c[100];
        int local_208;
        int local_204;
        char local_200[100];
        int local_19c;
        char local_198[100];
        int local_134;
        char local_130;
        char pad_1[199];
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_134 = 0;
    _f.local_208 = 0;
    _f.local_19c = 0;
    _f.local_270 = 0;
    _f.local_4 = 0;
    if (param_2 == 1) {
        LoadStringA(DAT_006f7348, 0x21f1, (int)DAT_006dace0, 0xff);
        _f.local_274 = (int)DAT_006dace0;
        strcpy((int)_f.local_26c, _f.local_274);
        LoadStringA(DAT_006f7348, 0x21f3, (int)DAT_006dace0, 0xff);
        _f.local_278 = (int)DAT_006dace0;
        strcpy((int)_f.local_200, _f.local_278);
        LoadStringA(DAT_006f7348, 0x21f2, (int)DAT_006dace0, 0xff);
        _f.local_27c = (int)DAT_006dace0;
        strcpy((int)_f.local_68, _f.local_27c);
        LoadStringA(DAT_006f7348, 0x21f4, (int)DAT_006dace0, 0xff);
        _f.local_280 = (int)DAT_006dace0;
        strcpy((int)_f.local_198, _f.local_280);
        LoadStringA(DAT_006f7348, 0x21f0, (int)DAT_006e8a00, 0xff);
        _f.local_204 = (int)DAT_006e8a00;
    }
    else {
        LoadStringA(DAT_006f7348, 0x21eb, (int)DAT_006dace0, 0xff);
        _f.local_284 = (int)DAT_006dace0;
        strcpy((int)_f.local_26c, _f.local_284);
        LoadStringA(DAT_006f7348, 0x21ed, (int)DAT_006dace0, 0xff);
        _f.local_288 = (int)DAT_006dace0;
        strcpy((int)_f.local_200, _f.local_288);
        LoadStringA(DAT_006f7348, 0x21ef, (int)DAT_006dace0, 0xff);
        _f.local_28c = (int)DAT_006dace0;
        strcpy((int)_f.local_68, _f.local_28c);
        LoadStringA(DAT_006f7348, 0x21ee, (int)DAT_006dace0, 0xff);
        _f.local_290 = (int)DAT_006dace0;
        strcpy((int)_f.local_198, _f.local_290);
        LoadStringA(DAT_006f7348, 0x21ec, (int)DAT_006e8a00, 0xff);
        _f.local_204 = (int)DAT_006e8a00;
    }
    _f.local_130 = 0;
    if (param_1 > -1) {
        if (*(unsigned char *)(DAT_0069eb44 + param_1 * 0xe78) == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_26c, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
        }
        if (*(unsigned char *)(DAT_0069eb3c + param_1 * 0xe78) == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_200, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
        }
        if (*(unsigned char *)(DAT_0069eb48 + param_1 * 0xe78) == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_68, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
        }
        if (*(unsigned char *)(DAT_0069eb37 + param_1 * 0xe78) == 4) {
            sprintf((int)&_f.local_130, (int)_f.local_198, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
        }
    }
    else {
        for (param_1 = 0; param_1 < 0xd; param_1++) {
            if (*(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) == 1) {
                if (*(unsigned char *)(DAT_0069eb44 + param_1 * 0xe78) == 5) {
                    sprintf((int)&_f.local_130, (int)_f.local_26c, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
                }
                else {
                    if (*(unsigned char *)(DAT_0069eb3c + param_1 * 0xe78) == 5) {
                        sprintf((int)&_f.local_130, (int)_f.local_200, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
                    }
                    else {
                        if (*(unsigned char *)(DAT_0069eb48 + param_1 * 0xe78) == 5) {
                            sprintf((int)&_f.local_130, (int)_f.local_68, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
                        }
                        else {
                            if (*(unsigned char *)(DAT_0069eb37 + param_1 * 0xe78) == 4) {
                                sprintf((int)&_f.local_130, (int)_f.local_198, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_1 * 0xe78) * 0x14));
                            }
                        }
                    }
                }
            }
        }
    }
    if (_f.local_130 != 0) {
        FUN_0044d760(DAT_006e932c, (int)&_f.local_130, _f.local_204, 0);
        return 0;
    }
    else {
        return 1;
    }
}
