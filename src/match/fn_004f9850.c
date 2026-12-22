// MATCH: exact
// Oracle function at virtual address 0x004f9850.

extern int DAT_0058aa20;
extern int DAT_0058aa24;
extern int DAT_0058aa34;
extern int DAT_0058aa38;
extern char DAT_0071b580[];
extern char DAT_0071b584[];
extern char DAT_0071b588[];
extern int FUN_004f9bd0();
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strncpy();
extern int tolower();

void FUN_004f9850(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        char local_1b0;
        char pad_1[3];
        int local_1ac;
        int local_1a8;
        char local_1a4[200];
        int local_dc;
        char local_d8[200];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = (int)_f.local_1a4;
    _f.local_1ac = (int)_f.local_d8;
    if ((param_1 & DAT_0058aa20) != 0 && DAT_0058aa38 != 0) {
        *(char *)(_f.local_1ac) = 0;
        if ((DAT_0058aa24 & 1) != 0) {
            strcat(_f.local_1ac, FUN_004f9bd0(param_1));
        }
        if ((DAT_0058aa24 & 4) != 0) {
            strcat(_f.local_1ac, param_3);
        }
        if ((DAT_0058aa24 & 8) != 0) {
            sprintf(strchr(_f.local_1ac, 0), "(%d)", param_4);
        }
        strcat(_f.local_1ac, " : ");
        if ((DAT_0058aa24 & 2) != 0) {
            sprintf(strchr(_f.local_1ac, 0), "(%s)     ", param_2);
        }
        if ((DAT_0058aa24 & 0x10) != 0) {
            strncpy(_f.local_10, (int)_f.local_d8, 0xc7);
            strncpy(_f.local_10, param_5, 0xc7);
            _f.local_dc = (int)&param_6;
            while ((_f.local_1a8 = strchr(_f.local_10, 0x25)) != 0) {
                *(char *)(_f.local_1a8) = 0;
                strcat(_f.local_1ac, _f.local_10);
                _f.local_1a8++;
                _f.local_10 = _f.local_1a8;
                _f.local_1b0 = tolower(*(char *)(_f.local_10));
                _f.local_10++;
                if (_f.local_1b0 == 0x63) {
                    _f.local_dc += 4;
                    sprintf(strchr(_f.local_1ac, 0), (int)DAT_0071b580, *(char *)(_f.local_dc - 4));
                }
                else {
                    if (_f.local_1b0 == 0x64) {
                        _f.local_dc += 4;
                        sprintf(strchr(_f.local_1ac, 0), (int)DAT_0071b584, *(int *)(_f.local_dc - 4));
                    }
                    else {
                        if (_f.local_1b0 == 0x6c && *(char *)(_f.local_10) == 0x64) {
                            _f.local_dc += 4;
                            sprintf(strchr(_f.local_1ac, 0), (int)DAT_0071b588, *(int *)(_f.local_dc - 4));
                            _f.local_10++;
                        }
                        else {
                            if (_f.local_1b0 == 0x73) {
                                _f.local_dc += 4;
                                _f.local_c = *(int *)(_f.local_dc - 4);
                                while (*(char *)(_f.local_c) != 0) {
                                    _f.local_4 = strchr(_f.local_1ac, 0);
                                    *(char *)(_f.local_4) = *(char *)(_f.local_c);
                                    _f.local_4++;
                                    *(char *)(_f.local_4) = 0;
                                    _f.local_c++;
                                }
                            }
                        }
                    }
                }
            }
            strcat(_f.local_1ac, _f.local_10);
        }
        SendMessageA(DAT_0058aa34, 0x181, -1, (int)_f.local_d8);
        _f.local_8 = SendMessageA(DAT_0058aa34, 0x18b, 0, 0);
        _f.local_8--;
        SendMessageA(DAT_0058aa34, 0x186, _f.local_8, 0);
        if (_f.local_8 > 0xc8) {
            SendMessageA(DAT_0058aa34, 0x182, 0, 0);
        }
    }
}
