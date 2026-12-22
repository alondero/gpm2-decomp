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

void FUN_004f9850(int param_1, int param_2, int text, int param_4, int text_2, int param_6)
{
#pragma pack(push, 1)
    struct {
        char letter;
        char pad_1[3];
        int text;
        int local_1a8;
        char local_1a4[200];
        int local_dc;
        char lparam[200];
        int text_2;
        int local_c;
        int wparam;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.text_2 = (int)_f.local_1a4;
    _f.text = (int)_f.lparam;
    if ((param_1 & DAT_0058aa20) != 0 && DAT_0058aa38 != 0) {
        *(char *)(_f.text) = 0;
        if ((DAT_0058aa24 & 1) != 0) {
            strcat(_f.text, FUN_004f9bd0(param_1));
        }
        if ((DAT_0058aa24 & 4) != 0) {
            strcat(_f.text, text);
        }
        if ((DAT_0058aa24 & 8) != 0) {
            sprintf(strchr(_f.text, 0), "(%d)", param_4);
        }
        strcat(_f.text, " : ");
        if ((DAT_0058aa24 & 2) != 0) {
            sprintf(strchr(_f.text, 0), "(%s)     ", param_2);
        }
        if ((DAT_0058aa24 & 0x10) != 0) {
            strncpy(_f.text_2, (int)_f.lparam, 0xc7);
            strncpy(_f.text_2, text_2, 0xc7);
            _f.local_dc = (int)&param_6;
            while ((_f.local_1a8 = strchr(_f.text_2, 0x25)) != 0) {
                *(char *)(_f.local_1a8) = 0;
                strcat(_f.text, _f.text_2);
                _f.local_1a8++;
                _f.text_2 = _f.local_1a8;
                _f.letter = tolower(*(char *)(_f.text_2));
                _f.text_2++;
                if (_f.letter == 0x63) {
                    _f.local_dc += 4;
                    sprintf(strchr(_f.text, 0), (int)DAT_0071b580, *(char *)(_f.local_dc - 4));
                }
                else {
                    if (_f.letter == 0x64) {
                        _f.local_dc += 4;
                        sprintf(strchr(_f.text, 0), (int)DAT_0071b584, *(int *)(_f.local_dc - 4));
                    }
                    else {
                        if (_f.letter == 0x6c && *(char *)(_f.text_2) == 0x64) {
                            _f.local_dc += 4;
                            sprintf(strchr(_f.text, 0), (int)DAT_0071b588, *(int *)(_f.local_dc - 4));
                            _f.text_2++;
                        }
                        else {
                            if (_f.letter == 0x73) {
                                _f.local_dc += 4;
                                _f.local_c = *(int *)(_f.local_dc - 4);
                                while (*(char *)(_f.local_c) != 0) {
                                    _f.local_4 = strchr(_f.text, 0);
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
            strcat(_f.text, _f.text_2);
        }
        SendMessageA(DAT_0058aa34, 0x181, -1, (int)_f.lparam);
        _f.wparam = SendMessageA(DAT_0058aa34, 0x18b, 0, 0);
        _f.wparam--;
        SendMessageA(DAT_0058aa34, 0x186, _f.wparam, 0);
        if (_f.wparam > 0xc8) {
            SendMessageA(DAT_0058aa34, 0x182, 0, 0);
        }
    }
}
